# ROOT-003: 암묵적 설정 대신 모든 빌드 옵션 명시적으로 작성하기

## 핵심 포인트

file(GLOB ...) 쓰지 말고 파일 하나하나 CMakeLists.txt에 직접 적어라. 귀찮아도 이게 정답이다. CMake는 CMakeLists.txt가 수정될 때만 재구성하기 때문에, glob 쓰면 새 파일 추가해도 빌드에 안 들어가는 고스팅 현상이 생긴다.

## 경험 스토리

### "파일 추가했는데 왜 안 돼?"

처음엔 편하자고 glob을 썼다. `file(GLOB SOURCES "src/*.cpp")` 이렇게 해두면 알아서 파일 다 가져오니까 얼마나 편해? 파일 추가할 때마다 CMakeLists.txt 수정 안 해도 되고.

그런데 진짜 이상한 일이 생기기 시작했다. 새 파일 추가하고 빌드했는데, 내가 만든 함수를 못 찾는다는 거다. "undefined reference to..." 에러가 뜨는데, 분명히 파일은 있단 말이야.

더 웃긴 건, 팀원이 "은성, 새 기능 추가했어요" 하고 푸시했는데, 내 쪽에서는 빌드가 안 되는 거다. 파일은 있는데 빌드에 포함이 안 돼서. 결국 알고 보니 CMake 캐시 때문이었다.

### CMake 캐시와의 전쟁

glob은 CMake configure 할 때만 파일 목록을 가져온다. 그래서 새 파일 추가해도 CMakeLists.txt가 안 바뀌니까 재구성을 안 한다. 빌드는 되는데 새 파일은 무시하는 거지.

이걸 해결하려고 온갖 뻘짓을 다 했다:

- CMakeLists.txt에 빈 줄 넣었다가 지우기
- 주석 추가했다가 삭제하기
- 심지어 `touch CMakeLists.txt`로 수정 시간 바꾸기
- 결국엔 `rm -rf build` 하고 처음부터 다시...

완전 시간 낭비였다. 특히 CI/CD에서 이런 일 생기면 진짜 빡친다. 로컬에서는 잘 되는데 CI에서만 안 되고, 캐시 지우고 다시 해도 안 되고...

### 팀 협업의 악몽

가장 큰 문제는 협업할 때였다. A가 새 기능 추가해서 파일 3개 만들고 푸시했는데, B 쪽에서는 pull 받고 빌드해도 그 파일들이 빌드에 안 들어간다.

"은성, 빌드는 되는데 기능이 안 돼요"
"파일 있어요?"
"네 있는데요?"
"그럼 왜 안 되지... 아 또 캐시구나"

이런 대화를 몇 번이나 했는지 모른다. 매번 "build 폴더 지우고 다시 해보세요" 이 말만 반복했다.

### 환경별 분기의 필요성

나중에 더 복잡한 상황이 생겼다. Windows와 Linux에서 구현을 다르게 해야 하는 경우였다. 예를 들어:

- 카메라 드라이버가 OS마다 다름
- 시리얼 통신 구현이 플랫폼마다 다름
- GPU 가속 코드가 환경마다 다름

glob으로는 이걸 깔끔하게 처리하기 어려웠다. 파일명에 규칙을 만들어서 필터링하려고 했는데, 그것도 복잡하고 실수하기 쉬웠다.

### 명시적 관리로 전환

결국 CMake 공식 문서 보니까 "Don't use file(GLOB)"이라고 대놓고 써있더라. 그래서 모든 파일을 명시적으로 적기 시작했다:

```cmake
set(SOURCES
    src/main.cpp
    src/slam/visual_odometry.cpp
    src/slam/mapping.cpp
    src/camera/driver.cpp
)

if(WIN32)
    list(APPEND SOURCES src/camera/driver_windows.cpp)
elseif(UNIX)
    list(APPEND SOURCES src/camera/driver_linux.cpp)
endif()
```

귀찮긴 한데, 확실히 문제가 사라졌다. 파일 추가하면 CMakeLists.txt도 수정해야 하니까 자동으로 재구성되고, 뭐가 추가됐는지 git diff로도 바로 보이고.

## 실제 적용 방법

### 명시적 파일 관리의 기본 구조

glob 쓰지 말고 파일을 하나하나 명시적으로 나열한다. 귀찮아도 이게 정답이다.

### 1. 기본 파일 리스트 구성

```cmake
set(LIBRARY_SOURCES
    source/core/engine.cpp
    source/core/manager.cpp
    source/utils/helper.cpp
    source/utils/logger.cpp
)
```

**핵심 원칙**:

- 소스 파일(cpp)만 명시적으로 관리 (헤더는 include 디렉토리로 관리)
- 경로를 풀패스로 명확하게 적기
- 알파벳 순서로 정렬해서 찾기 쉽게

### 2. 환경별 조건부 파일 추가

OS나 컴파일러에 따라 다른 구현을 써야 할 때:

```cmake
if(WIN32)
    list(APPEND LIBRARY_SOURCES
        source/platform/windows/serial.cpp
        source/platform/windows/camera.cpp
    )
elseif(APPLE)
    list(APPEND LIBRARY_SOURCES
        source/platform/macos/serial.cpp
        source/platform/macos/camera.cpp
    )
elseif(UNIX)
    list(APPEND LIBRARY_SOURCES
        source/platform/linux/serial.cpp
        source/platform/linux/camera.cpp
    )
endif()
```

이렇게 하면 어떤 환경에서 어떤 파일이 빌드되는지 CMakeLists.txt만 봐도 바로 안다. 파일명은 동일하게 유지하고 폴더로 구분하는 게 추상화의 핵심이다.

### 3. 모듈별로 파일 그룹화

프로젝트가 커지면 모듈별로 나누는 게 좋다:

```cmake
# Visual SLAM 모듈
set(SLAM_SOURCES
    source/slam/visual_odometry.cpp
    source/slam/mapping.cpp
    source/slam/loop_closure.cpp
)

# 카메라 모듈
set(CAMERA_SOURCES
    source/camera/capture.cpp
    source/camera/calibration.cpp
    source/camera/undistort.cpp
)

# 전체 소스 합치기
set(ALL_SOURCES
    ${SLAM_SOURCES}
    ${CAMERA_SOURCES}
    source/main.cpp
)
```

### 4. 파일 추가/삭제 작업 흐름

**파일 추가할 때**:

1. 새 cpp 파일 생성 (hpp는 include 디렉토리에)
2. CMakeLists.txt 열어서 cpp 파일만 리스트에 추가
3. 빌드하면 자동으로 재구성됨
4. git commit 할 때 파일과 CMakeLists.txt 변경사항이 함께 들어감

**파일 삭제할 때**:

1. CMakeLists.txt에서 먼저 제거
2. 실제 파일 삭제
3. 빌드 확인

### 5. 팀 협업 시 규칙

- **PR/MR 규칙**: 새 파일 추가하는 PR에는 반드시 CMakeLists.txt 수정이 포함되어야 함
- **코드 리뷰**: CMakeLists.txt 변경사항 확인 필수
- **커밋 메시지**: "Add feature X" 할 때 어떤 파일들이 추가됐는지 명시

### 왜 이렇게 해야 하나?

1. **재구성 보장**: CMakeLists.txt 수정하면 무조건 재구성됨
2. **명확한 변경사항**: git diff로 뭐가 추가/삭제됐는지 바로 보임
3. **환경별 분기 용이**: 플랫폼별로 다른 구현 쓰기 쉬움
4. **디버깅 편함**: 어떤 파일이 빌드에 포함되는지 명확함
5. **CI/CD 안정성**: 캐시 문제로 인한 빌드 실패 없음

## 체크포인트

### 잘 적용되었는지 확인하는 방법

#### ✅ 명시적 파일 관리

- file(GLOB ...) 사용하지 않는가?
- 모든 cpp 파일이 CMakeLists.txt에 명시되어 있는가?
- 파일 추가/삭제 시 CMakeLists.txt도 함께 수정하는가?

#### ✅ 구조화된 관리

- 소스 파일들이 체계적으로 관리되는가?
- 모듈별로 파일 리스트가 그룹화되어 있는가?
- 환경별 조건부 파일이 명확하게 분기되어 있는가?
- 파일 리스트가 정렬되어 있어 찾기 쉬운가?

#### ✅ 팀 협업

- 새 파일 추가하는 커밋에 CMakeLists.txt 수정이 포함되는가?
- PR/MR에서 빌드 파일 변경사항이 명확하게 보이는가?
- 다른 사람이 pull 받았을 때 재구성 없이 빌드되는가?

#### ✅ 빌드 안정성

- 새 파일 추가 후 즉시 빌드에 포함되는가?
- CI/CD에서 로컬과 동일하게 빌드되는가?
- 캐시 지우기 없이도 정상 동작하는가?

#### ⚠️ 위험 신호들

- "빌드는 되는데 함수를 못 찾아요" 같은 말이 나온다
- "build 폴더 지우고 다시 해보세요"를 자주 한다
- 새 파일 추가했는데 빌드에 안 들어간다
- CI와 로컬 빌드 결과가 다르다
- CMakeLists.txt에 의미 없는 수정을 해서 재구성을 유도한다

### 실제 경험

이거 적용하고 나서 "파일 추가했는데 안 돼요" 같은 소리 한 번도 안 들었다. 처음엔 파일 하나하나 적는 게 귀찮았는데, 나중에 보니 이게 훨씬 깔끔하더라.

특히 플랫폼별로 다른 구현 쓸 때 진짜 편하다. source/platform/windows/camera.cpp, source/platform/linux/camera.cpp 이렇게 폴더로 구분하고 파일명은 동일하게 하니까, 인터페이스는 같은데 구현만 다르다는 게 명확해진다.

glob 쓸 때는 캐시 문제로 삽질하느라 시간 엄청 날렸는데, 지금은 그런 거 없다. 파일 추가하면 CMakeLists.txt 수정하고, 빌드하면 끝. 심플하다.
