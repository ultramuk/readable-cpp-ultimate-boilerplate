# ROOT-004: 분산된 설정 대신 최상위에서 모든 빌드 설정 통합 관리하기

## 핵심 포인트

빌드 설정이 여기저기 흩어져 있으면 반드시 문제가 생긴다. C++ 표준 버전, 컴파일 옵션, 빌드 타입 등 모든 설정을 최상위 CMakeLists.txt에서 한 번에 관리해야 한다. 서브모듈이든 외부 프로젝트든 모두 동일한 빌드 옵션으로 컴파일되도록 강제하는 게 핵심이다.

## 경험 스토리

### C++11 하이재킹 사건

C++17로 프로젝트 개발하고 있었는데, 어느 날 갑자기 빌드가 깨지기 시작했다. 에러 메시지를 보니 `std::optional`을 못 찾는다는 거다. 아니 C++17 쓰고 있는데 왜?

한참을 뒤져보니 어떤 서브모듈에서 제멋대로 `set(CMAKE_CXX_STANDARD 11)`을 박아놨더라. 그 모듈 이후로 빌드되는 모든 타겟이 C++11로 컴파일되고 있었다. 진짜 어이가 없었다.

### 산발적인 옵션 지옥

더 큰 문제는 컴파일 옵션이 여기저기 흩어져 있을 때였다. 어떤 모듈은 Warning을 에러로 처리하고, 어떤 모듈은 Warning을 무시하고, 어떤 모듈은 최적화 켜고, 어떤 모듈은 디버그 심볼 넣고... 완전 뒤죽박죽이었다.

디버깅하려고 빌드 로그 뒤지는데, 각 파일마다 컴파일 옵션이 다 달라서 뭐가 뭔지 파악이 안 됐다. "왜 이 파일만 최적화가 안 돼있지?" "왜 여기서만 Warning이 에러로 처리되지?" 이런 질문에 답하려면 CMakeLists.txt 파일을 전부 다 뒤져야 했다.

### 서브모듈의 반란

외부 프로젝트를 서브모듈로 가져왔는데, 그 프로젝트가 자기 CMakeLists.txt에서 컴파일 옵션을 막 바꿔버리는 거다. 내 프로젝트는 Release 모드로 빌드하고 싶은데, 서브모듈이 Debug 모드로 강제 변경해버리고. C++17 쓰고 싶은데 C++14로 다운그레이드시키고.

이런 일이 반복되니까 "아, 이건 반드시 중앙에서 관리해야겠다"는 생각이 들었다.

### 최상위 중앙 관리의 깨달음

결국 모든 빌드 설정을 최상위 CMakeLists.txt에서 관리하기로 했다. 별도로 뭔가 복잡한 시스템 만들 필요도 없었다. 그냥 최상위에서 한 번 설정하면 모든 서브디렉토리와 서브모듈에 자동으로 적용되니까.

```cmake
# 최상위 CMakeLists.txt
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
```

이렇게 하니까 어떤 놈도 C++ 버전을 제멋대로 바꿀 수 없게 됐다. 서브모듈을 가져와도, 외부 프로젝트를 추가해도, 모두 내가 정한 C++17로 컴파일된다.

## 실제 적용 방법

빌드 설정의 중앙 집중 관리는 단순히 편의를 위한 게 아니다. 이건 빌드 시스템의 일관성과 예측 가능성을 보장하는 핵심 원칙이다.

### 전체 빌드 설정 구조 오버뷰

```cmake
# 최상위 CMakeLists.txt
cmake_minimum_required(VERSION 3.20)
project(my_slam_robot VERSION 1.0.0)

# 1. C++ 표준 설정 - 프로젝트 전체에 강제 적용
set(CMAKE_CXX_STANDARD 17 CACHE STRING "" FORCE)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 2. 컴파일 옵션 - 모든 타겟에 적용
add_compile_options(-Wall -Wextra -Werror)

# 3. 빌드 타입별 설정
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

# 4. 서브디렉토리 추가
add_subdirectory(library)
add_subdirectory(dependency)
add_subdirectory(application)
```

### 1. 설정의 계층 구조 이해하기

CMake에서 설정은 계층적으로 전파된다. 최상위에서 설정하면 모든 서브디렉토리와 타겟에 상속된다. 이 원리를 제대로 이해하고 활용해야 한다.

#### 전파 원칙의 실제 동작

```cmake
# 최상위 CMakeLists.txt에서 설정
set(CMAKE_CXX_STANDARD 17)

# library/CMakeLists.txt
# CMAKE_CXX_STANDARD는 자동으로 17로 설정됨

# dependency/externals/CMakeLists.txt
# CMAKE_CXX_STANDARD는 여전히 17

# 문제: 서브모듈이 중간에서 바꿔버리면
# dependency/internals/some_module/CMakeLists.txt
set(CMAKE_CXX_STANDARD 11)  # 이 아래 모든 것이 C++11로 바뀜!
```

**핵심 원칙**:

- 최상위 설정 → 모든 서브디렉토리로 전파
- 서브디렉토리 설정 → 그 아래 디렉토리에만 영향
- 타겟별 설정 → 해당 타겟에만 적용

문제는 서브모듈이나 외부 라이브러리가 중간에서 이 설정을 바꿔버리면 그 아래 모든 것이 영향을 받는다는 거다.

### 2. 강제 설정의 필요성

단순히 변수를 설정하는 것과 강제로 고정하는 것은 다르다. CACHE와 FORCE를 사용하면 하위 레벨에서 설정을 변경할 수 없게 만들 수 있다.

#### 일반 설정 vs 강제 설정

```cmake
# 일반 설정 - 서브모듈이 바꿀 수 있음
set(CMAKE_CXX_STANDARD 17)

# 강제 설정 - 절대 못 바꿈
set(CMAKE_CXX_STANDARD 17 CACHE STRING "C++ Standard" FORCE)

# 서브모듈에서 이렇게 해도 소용없음
set(CMAKE_CXX_STANDARD 11)  # FORCE로 설정했으면 무시됨
```

이 차이를 이해하고 의도적으로 선택해야 한다. 특히 외부 라이브러리를 가져올 때는 FORCE를 써서 내가 원하는 설정을 강제해야 한다.

### 3. 빌드 정책의 명시적 선언

프로젝트의 빌드 정책을 최상위에서 명확하게 선언한다. 이건 단순한 설정이 아니라 프로젝트의 빌드 철학을 코드로 표현하는 거다.

#### 핵심 정책들의 실제 구현

```cmake
# C++ 표준 버전 정책
set(CMAKE_CXX_STANDARD 17 CACHE STRING "" FORCE)
set(CMAKE_CXX_STANDARD_REQUIRED ON)  # 17 못 쓰면 빌드 실패
set(CMAKE_CXX_EXTENSIONS OFF)  # GNU 확장 같은 거 안 씀

# Warning 정책 - 모든 경고를 에러로
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR
   CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    add_compile_options(-Wall -Wextra -Werror)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    add_compile_options(/W4 /WX)
endif()

# 최적화 정책 - 빌드 타입별로 명확히 구분
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# 플랫폼 지원 정책 - 지원 안 하는 플랫폼은 빌드 실패
if(NOT (UNIX OR WIN32))
    message(FATAL_ERROR "Unsupported platform")
endif()
```

### 4. 서브모듈 통제 전략

외부 프로젝트나 서브모듈이 빌드 설정을 망치지 못하게 하는 전략이 필요하다.

#### 통제 방법의 실제 적용

```cmake
# 서브모듈 추가 전에 현재 설정 저장
set(SAVED_CXX_STANDARD ${CMAKE_CXX_STANDARD})
set(SAVED_BUILD_TYPE ${CMAKE_BUILD_TYPE})

# 서브모듈 추가
add_subdirectory(dependency/internals/problematic_module)

# 설정 강제 복원 (서브모듈이 뭔 짓을 했든 상관없음)
set(CMAKE_CXX_STANDARD ${SAVED_CXX_STANDARD} CACHE STRING "" FORCE)
set(CMAKE_BUILD_TYPE ${SAVED_BUILD_TYPE} CACHE STRING "" FORCE)

# 또는 애초에 FORCE로 고정해서 변경 자체를 차단
set(CMAKE_CXX_STANDARD 17 CACHE STRING "" FORCE)
add_subdirectory(dependency/internals/another_module)
# 이 모듈이 CMAKE_CXX_STANDARD를 바꾸려 해도 무시됨
```

### 5. 일관성 유지 전략

모든 타겟, 모든 파일이 동일한 규칙으로 빌드되도록 보장해야 한다.

#### 일관성 보장 방법의 실제 구현

```cmake
# 전역 컴파일 옵션 - 모든 타겟에 적용
add_compile_options(-Wall -Wextra)

# 전역 정의 - 모든 소스에서 사용 가능
add_compile_definitions(
    $<$<CONFIG:Debug>:DEBUG_MODE>
    $<$<CONFIG:Release>:RELEASE_MODE>
)

# 전역 include 경로
include_directories(${CMAKE_SOURCE_DIR}/library/include)

# 링크 옵션 통일
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -pthread")
```

### 왜 이렇게 해야 하나?

1. **예측 가능한 빌드**: 어디서 빌드하든 동일한 결과가 나온다
2. **충돌 방지**: C++ 버전이나 옵션 충돌로 인한 링킹 에러를 원천 차단한다
3. **디버깅 시간 단축**: 빌드 설정 문제를 찾느라 시간 낭비하지 않는다
4. **팀 협업 개선**: 모두가 동일한 빌드 환경에서 작업하게 된다
5. **외부 라이브러리 통제**: 서브모듈이 전체 프로젝트를 망치는 걸 방지한다

## 체크포인트

### 잘 적용되었는지 확인하는 방법

#### ✅ 중앙 집중 관리

- 모든 빌드 설정이 최상위 CMakeLists.txt에 있는가?
- C++ 표준 버전이 한 곳에서만 정의되는가?
- 컴파일 옵션이 최상위에서 한 번만 설정되는가?
- 빌드 타입 설정이 중앙에서 관리되는가?

#### ✅ 강제 적용

- CACHE와 FORCE를 사용해서 설정을 고정했는가?
- 서브모듈이 설정을 덮어쓸 수 없게 했는가?
- CMAKE_CXX_STANDARD_REQUIRED를 ON으로 설정했는가?

#### ✅ 일관성

- 모든 타겟이 똑같은 C++ 표준 쓰는가?
- Warning 레벨이 전체 프로젝트에서 일관되는가?
- 최적화 옵션이 빌드 타입에 따라 일관되게 적용되는가?

#### ✅ 명확성

- 빌드 설정을 확인하려면 어디를 봐야 하는지 명확한가?
- 새로운 개발자가 빌드 옵션을 쉽게 파악할 수 있는가?
- 설정 변경이 필요할 때 어디를 수정해야 하는지 바로 아는가?

#### ⚠️ 위험 신호들

- 서브디렉토리에 `set(CMAKE_CXX_STANDARD ...)` 같은 코드가 있다
- 각 모듈마다 다른 컴파일 옵션을 사용한다
- "왜 이 파일만 다르게 컴파일되지?" 같은 질문이 나온다
- 빌드 설정 찾으려고 여러 CMakeLists.txt를 뒤져야 한다
- 서브모듈 추가할 때마다 빌드 설정이 꼬인다

### 실제 경험

이거 적용하고 나서 C++ 버전 충돌 문제가 완전히 사라졌다. 예전엔 "어? 왜 여기서 C++11 쓰지?" 하면서 한참을 뒤졌는데, 이제는 그런 일이 없다.

특히 외부 라이브러리 가져올 때 진짜 편해졌다. 그 라이브러리가 내부에서 뭔 짓을 하든, 내가 정한 C++17과 컴파일 옵션으로 강제로 빌드된다. 서브모듈의 반란? 이제 불가능하다.

팀원들도 "빌드 설정 어디서 바꿔요?" 물으면 "최상위 CMakeLists.txt 보세요" 한 마디면 끝이다. 더 이상 "어느 파일에서 설정하는지 모르겠어요" 같은 소리 안 듣는다.
