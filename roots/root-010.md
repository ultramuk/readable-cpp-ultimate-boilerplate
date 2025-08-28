# ROOT-010: 별도 검증 단계 대신 빌드와 검증을 하나로 통합해서 우회 방지하기

## 핵심 포인트

검증 프로세스가 빌드와 분리되어 있으면 반드시 우회된다. 포매터나 린터를 따로 돌리는 건 선택사항이 되고, 선택사항은 100% 무시된다. 빌드 = 검증 완료 상태가 되도록 빌드 파이프라인에 완전히 통합해야 한다.

CI에만 넣지 말고 로컬 빌드에도 넣어라. CI에서만 검증하면 이미 늦다. 빌드할 때마다 검증이 자동으로 돌아가서 문제를 바로바로 잡아야 한다.

## 경험 스토리

### CI 실패의 무한 반복

처음엔 검증을 CI에만 넣었다. PR 올리면 CI가 돌면서 포매팅 체크, 린팅 체크하는 방식이었다.

결과는 참혹했다:

```bash
# 개발자 A의 일상
git commit -m "기능 구현 완료"
git push
# CI 실패: 포매팅 에러
# "아 씨... 포매터 안 돌렸네"
clang-format -i src/*.cpp
git commit -m "포매팅 수정"
git push
# CI 실패: 린팅 에러
# "아... 린터도..."
```

이게 하루에 몇 번씩 반복됐다. PR 하나 올리려면 3-4번은 왔다 갔다 해야 했다.

더 큰 문제는 **개발 흐름을 끊는다**는 거였다. 로직 짜는데 집중하다가 CI 실패 알림 받고, 다시 돌아와서 포매팅 고치고... 진짜 비효율적이었다.

### 불량배(?)들의 검증 회피 시도

상황이 이러니까 개발자들이 우회 방법을 찾기 시작했다.

**1단계: 검증 건너뛰기 요구**

"빠른 빌드 옵션 만들어주세요. 검증 없이 컴파일만 하는 거요."

안 된다고 했다. 검증 없는 빌드는 미완성 빌드다.

**2단계: 로컬에서는 안 돌리기**

"어차피 CI에서 체크하니까 로컬에서는 안 해도 되죠?"

이것도 안 된다. CI에서 잡히면 이미 늦다.

**3단계: 검증 실패해도 빌드 계속**

"경고로만 하면 안 될까요? 빌드는 되게 하고요."

절대 안 된다. 경고는 무시된다. 100% 확률로.

내가 코드 품질의 수호자 역할을 했다. 이런 불량배(?)들의 모든 시도를 차단했다.

### 빌드 파이프라인 완전 통합의 깨달음

결국 깨달았다. **검증이 빌드의 일부가 되어야 한다**. 선택이 아니라 필수가 되어야 한다.

```cmake
# 빌드할 때마다 자동으로 포매팅
add_custom_target(format
    COMMAND clang-format -i ${ALL_SOURCE_FILES}
    COMMENT "Formatting code..."
)

# 빌드 전에 포매팅 강제 실행
add_dependencies(${TARGET} format)

# 린팅도 빌드에 통합
add_custom_target(lint
    COMMAND clang-tidy ${ALL_SOURCE_FILES}
    COMMENT "Running linter..."
)

# 린팅 실패하면 빌드 실패
add_dependencies(${TARGET} lint)
```

이제 `cmake --build .` 한 번이면:

1. 코드 자동 포매팅
2. 린팅 체크 (실패하면 여기서 멈춤)
3. 컴파일
4. 링킹
5. 테스트 실행 (실패하면 빌드 실패)

검증을 건너뛰는 게 불가능해졌다. 빌드 = 검증 완료가 됐다.

### 불량배(?)들의 최후 발악

통합 후에도 불량배(?)들은 포기하지 않았다.

**"급할 때는 어쩔 수 없잖아요!"**

급할수록 검증이 더 중요하다. 급하게 짠 코드일수록 버그가 많다.

**"시뮬레이션에서만 돌릴 건데요!"**

시뮬레이션이든 실제 타겟이든 코드 품질은 동일해야 한다.

**"이거 임시 코드에요!"**

임시 코드가 영구 코드가 되는 확률 100%.

모든 변명을 차단했다. 예외는 없다.

## 실제 적용 방법

빌드 프로세스 통합은 단순히 명령어 몇 개 추가하는 게 아니다. 개발 문화를 바꾸는 거다.

### 전체 빌드 파이프라인 오버뷰

```cmake
# 최상위 CMakeLists.txt
cmake_minimum_required(VERSION 3.20)
project(my_slam_robot VERSION 1.0.0)

# 1. 포매팅 - 모든 소스 파일 대상
add_custom_target(format
    COMMAND find ${CMAKE_SOURCE_DIR} -name "*.cpp" -o -name "*.h"
            | xargs clang-format -i
    COMMENT "Auto-formatting all source files..."
    VERBATIM
)

# 2. 린팅 - 코드 품질 검증
add_custom_target(lint
    COMMAND clang-tidy ${ALL_SOURCE_FILES}
    DEPENDS format
    COMMENT "Running static analysis..."
)

# 3. 컴파일 - 검증 완료 후에만 수행
add_executable(${TARGET} ${SOURCES})
add_dependencies(${TARGET} lint)

# 4. 테스트 - 빌드 완료 후 자동 실행
enable_testing()
add_custom_target(run_test
    COMMAND ctest --output-on-failure
    DEPENDS ${TARGET}
    COMMENT "Running all test..."
)
add_dependencies(${TARGET} run_test)
```

### 1. 검증 단계의 순서가 중요하다

검증 과정의 순서를 잘못 설정하면 효율이 떨어진다.

#### 최적 순서의 실제 구현

```cmake
# 1단계: 포매팅 - 제일 빠르고 자동 수정
add_custom_target(format
    COMMAND clang-format -i ${SOURCE_FILES}
    COMMENT "Formatting code..."
)

# 2단계: 린팅 - 포매팅 후에 실행 (깨끗한 코드 기준)
add_custom_target(lint
    COMMAND clang-tidy ${SOURCE_FILES}
    DEPENDS format
    COMMENT "Running linter..."
)

# 3단계: 컴파일 - 검증 완료 후
add_library(${LIBRARY} ${SOURCES})
add_dependencies(${LIBRARY} lint)

# 4단계: 테스트 - 빌드 완료 후
add_custom_target(test
    COMMAND ctest --output-on-failure
    DEPENDS ${LIBRARY}
    COMMENT "Running unit test..."
)
add_dependencies(test ${LIBRARY})
```

**핵심 원칙**:

- 빠른 실패: 문제 있으면 최대한 빨리 실패
- 자동 수정 우선: 고칠 수 있는 건 자동으로 고침
- 의존성 명확화: 다음 단계는 이전 단계 성공 후에만
- 테스트 강제: 빌드 성공 = 모든 테스트 통과

### 2. 실패 지점 최적화

검증이 실패했을 때 어디서 실패했는지 바로 알 수 있어야 한다.

#### 명확한 실패 메시지

```cmake
add_custom_target(lint
    COMMAND clang-tidy ${SOURCE_FILES} --quiet
            --format-style=file
            --header-filter='${CMAKE_SOURCE_DIR}/.*'
    DEPENDS format
    COMMENT "Running static analysis..."
)

# 실패하면 즉시 중단
set_target_properties(lint PROPERTIES
    EXCLUDE_FROM_ALL FALSE
    EXCLUDE_FROM_DEFAULT_BUILD FALSE
)
```

**실패 메시지 예시**:

```bash
[ 25%] Formatting code... ✓
[ 50%] Running static analysis... ✗
/src/tracker.cpp:42:5: warning: unused variable 'temp'
make[2]: *** [lint] Error 1
```

한눈에 어느 파일, 몇 번째 줄에서 뭐가 문제인지 알 수 있다.

### 3. 우회 방지 전략

개발자들이 검증을 우회하려는 모든 시도를 원천 차단해야 한다.

#### 강제 적용 방법

```cmake
# 모든 타겟이 검증을 거쳐야 함
function(add_verified_executable target_name)
    add_executable(${target_name} ${ARGN})
    add_dependencies(${target_name} lint)
endfunction()

function(add_verified_library target_name)
    add_library(${target_name} ${ARGN})
    add_dependencies(${target_name} lint)
endfunction()

# 기본 add_executable, add_library 사용 금지
# 반드시 add_verified_* 사용하도록 강제
```

**우회 시도와 차단 방법**:

- "빠른 빌드" 요구 → 검증이 빠른 빌드다
- "검증 스킵" 요구 → 스킵 옵션 자체를 제공하지 않음
- "경고로만" 요구 → 경고 = 에러로 처리

### 4. 성능 최적화

검증이 너무 오래 걸리면 개발자들이 짜증낸다. 빠르게 만들어야 한다.

#### 병렬 처리와 증분 검증

```cmake
# 수정된 파일만 검증
add_custom_target(format_incremental
    COMMAND git diff --name-only HEAD |
            grep -E '\.(cpp|h)$$' |
            xargs -r clang-format -i
    COMMENT "Formatting changed files..."
)

# CPU 코어 수만큼 병렬 실행
add_custom_target(lint_parallel
    COMMAND clang-tidy ${SOURCE_FILES} -j ${CMAKE_BUILD_PARALLEL_LEVEL}
    DEPENDS format
    COMMENT "Running parallel linting..."
)
```

### 5. 개발 워크플로우 변화

**이전 (검증 분리)**:

```bash
# 코드 작성
vim src/tracker.cpp
# 수동 포매팅 (까먹기 쉬움)
clang-format -i src/tracker.cpp
# 수동 린팅 (까먹기 쉬움)
clang-tidy src/tracker.cpp
# 빌드
cmake --build .
# PR 올림
git push
# CI 실패... 다시...
```

**이후 (검증 통합)**:

```bash
# 코드 작성
vim src/tracker.cpp
# 빌드 (자동으로 포매팅, 린팅, 컴파일)
cmake --build .
# 끝. PR 올려도 CI 통과
git push
```

개발자는 로직에만 집중하면 된다. 검증과 테스트는 빌드가 알아서 한다.

### 6. CI/CD와의 일관성

로컬 빌드와 CI 빌드가 똑같아야 한다.

#### CI 설정 예시

```yaml
# .github/workflows/ci.yml
- name: Build and Test
  run: |
    mkdir build && cd build
    cmake ..
    cmake --build .  # 검증 + 빌드가 한 번에
    ctest           # 테스트 실행
```

CI에서 별도로 포매팅, 린팅, 테스트 체크를 하지 않는다. 로컬 빌드와 동일한 과정만 실행한다.

**핵심**: 로컬에서 빌드 성공하면 CI에서도 100% 성공한다.

## 체크포인트

### 잘 적용되었는지 확인하는 방법

#### ✅ 완전한 통합

- 빌드 한 번으로 모든 검증과 테스트가 완료되는가?
- 검증이나 테스트 없이 빌드하는 방법이 존재하지 않는가?
- 검증이나 테스트 실패하면 빌드가 실패하는가?
- 로컬 빌드와 CI 빌드가 동일한 과정을 거치는가?

#### ✅ 개발자 경험

- 개발자가 검증이나 테스트를 신경 쓸 필요가 없는가?
- 빌드 실패 시 문제 위치를 바로 파악할 수 있는가?
- 검증과 테스트로 인한 빌드 시간 증가가 합리적인가?

#### ✅ 품질 보장

- 빌드 성공 = 코드 품질 기준 통과 + 모든 테스트 통과인가?
- PR 올리기 전에 모든 문제가 로컬에서 잡히는가?
- CI 실패율이 현저히 낮아졌는가?

#### ⚠️ 위험 신호들

- 개발자들이 "빠른 빌드" 옵션을 요구한다
- 검증이나 테스트를 건너뛸 수 있는 방법이 존재한다
- CI에서만 검증이나 테스트 에러가 발견된다
- 검증, 테스트, 빌드가 별도 명령어로 실행된다
- "타겟 실험이 급해서"라는 변명이 통한다

### 실제 경험

이거 적용하고 나서 정말 개발하기 좋아졌다. 로직만 짜면 되니까.

**숫자로 보면**:

- CI 실패율: 60% → 5% (로컬에서 다 잡힘)
- 포매팅 커밋: 완전 사라짐
- 테스트 실패로 인한 타겟 실험 중단: 90% 감소
- 코드리뷰 시간: 50% 단축 (스타일 지적 없어짐)

**체감상**:

- 포매팅? 신경 끔 → 로직만 짬
- CI 빨간불? 이제 안 봄
- 테스트 실패? 로컬에서 바로 잡음
- 검증/테스트 스킵? 불가능

**불량배(?)들 반응**:

- 처음: "이거 불편해요"
- 한 달 후: "다른 프로젝트도 이렇게 해주세요"
- 지금: "검증 없으면 불안해요"

팀원들이 이제 검증이나 테스트 없는 빌드를 못 견딘다. "빌드 됐는데 테스트는??" 하면서 찾는다.

## 빌드 통합의 핵심 철학

제일 중요한 건 **선택권을 주지 않는다**는 거다.

### 검증과 테스트는 강제여야 한다

검증이나 테스트가 선택사항이면 100% 무시된다. 예외 없다.

- 검증/테스트 없이 빌드하는 방법 = 존재하지 않음
- 검증/테스트 실패하면 빌드 실패 = 협상 불가
- "타겟 실험이 급해서" 예외 = 인정 안 함

### 빌드 = 타겟에서 실행 가능한 상태

빌드가 성공했다는 건 그 코드가 실제 타겟에서 돌릴 수 있다는 뜻이어야 한다.

- 컴파일만 되면 끝 → 검증+테스트까지 통과해야 끝
- 빌드 성공 = 코드 품질 + 동작 보장
- PR 머지 가능한 상태 = 빌드 성공 상태

### 개발자는 로직에만 집중

포매팅, 린팅, 테스트는 기계가 할 일이다. 개발자는 SLAM 알고리즘과 타겟 제어 로직에만 집중하면 된다.

검증과 테스트를 빌드에 통합해라. 그럼 코드 품질과 동작은 자동으로 보장되고, 개발자는 정말 중요한 일에만 시간을 쓸 수 있다.

불량배(?)들의 모든 우회 시도를 차단해라. 코드 품질의 수호자가 되어라.
