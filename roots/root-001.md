# ROOT-001: 개발환경 차이를 빌드 시스템에서 자동 해결하기

## 핵심 포인트

빌드 시스템 레벨에서 개발환경을 추상화하면, 어떤 OS나 컴파일러에서든 동일한 빌드 프로세스를 유지할 수 있다. CMake의 조건문으로 환경별 차이를 격리시키는 게 핵심이다.

## 경험 스토리

### 지옥의 멀티플랫폼 개발

Visual SLAM 시스템 개발하면서 정말 미칠 뻔했다. 개발은 맥북이랑 Linux 워크스테이션에서 하고, 테스트는 ARM 보드에서 하고, 데모는 Windows PC에서 해야 했다. x64, ARM 아키텍처에 Linux, macOS, Windows OS까지... 완전 헬게이트였다.

처음엔 CMake는 썼는데 추상화를 제대로 안 했다. Windows 옵션, Linux 옵션, macOS 옵션이 CMakeLists.txt 안에 막 섞여있었다. if문도 중구난방이고, 어디에 뭘 넣어야 할지도 모르겠고... 완전 엉망이었다.

### CMake 스파게티 코드

옵션 하나 추가하려면 어디에 넣어야 할지 찾는 것부터가 일이었다. Windows 전용 옵션인지, 전체 공통인지, 디버그용인지... 다 섞여있어서 건드릴 때마다 다른 환경이 깨졌다. Linux에서는 잘 돌아가는데 Windows에서만 빌드 에러 나고, macOS에서는 링킹 에러 나고... "아, Windows에서만 안 돼요!" 이 소리를 몇 번이나 들었는지 모른다.

특히 MSVC는 정말 별종이었다. GCC랑 Clang은 그나마 비슷한데, MSVC는 완전 다른 세상이다. 경고 옵션도 다르고, 플래그도 다르고, 심지어 C++ 표준 준수도 제대로 안 한다. `/permissive-` 옵션 없으면 이상한 코드도 그냥 컴파일되더라.

### 도커도 만능은 아니다

"그냥 도커 쓰면 되는 거 아냐?"라고 할 수 있는데, Visual SLAM은 카메라도 써야 하고, GPU 가속도 필요하고, GUI도 띄워야 한다. 도커에서 이런 거 하려면 설정이 더 복잡해진다. 특히 ARM 보드용 도커 이미지 찾는 것도 쉽지 않고, 하드웨어 가속기 지원도 애매하고...

결국 깨달았다. 도커를 쓰든 안 쓰든, 일단 빌드 시스템 자체가 환경에 독립적이어야 한다는 걸.

### CMake가 답이었다

CMake로 추상화 레이어를 만들고 나니 세상이 달라졌다. 환경 감지는 CMake가 알아서 하고, 나는 그냥 if문으로 분기만 태우면 된다. `if(MSVC)` 안에는 MSVC 전용 옵션 넣고, `if(APPLE)` 안에는 macOS 전용 설정 넣고...

이제는 어떤 환경에서든 `cmake -GNinja .. && ninja` 하면 끝이다. Ninja로 통일했더니 Windows에서도 Linux에서도 똑같은 명령어로 빌드가 된다. 새로운 환경 추가할 때도 CMakeLists.txt에 if문 하나 추가하면 된다. CI/CD 구축도 간단해졌고, 도커 이미지 만들 때도 그냥 이 CMake 설정 그대로 쓰면 된다.

## 실제 적용 방법

고생 끝에 정리한 개발환경 추상화 방법이다. 그냥 이론적인 얘기 아니고, 실제로 Visual SLAM 프로젝트에서 맥북, Linux, Windows, ARM 보드 전부 지원하면서 검증해본 실전용 방법이다.

### CMake 추상화 전체 구조

```bash
CMakeLists.txt 구조:
├── OS 감지 및 분기 (WIN32, APPLE, UNIX)
├── 컴파일러 감지 및 분기 (MSVC, GCC, Clang)
├── 아키텍처 감지 및 분기 (x64, ARM)
├── 빌드 옵션 설정 (GUI, HW가속 등)
└── 지원 환경 검증 (에러 처리)
```

### 1. OS별 분기 - 운영체제 감지와 처리

CMake는 OS를 자동으로 감지해주는 변수들을 제공한다:

- `CMAKE_SYSTEM_NAME` - 정확한 OS 이름 (Windows, Darwin, Linux 등)
- `WIN32` - Windows 계열일 때 TRUE
- `APPLE` - Apple 플랫폼일 때 TRUE (macOS, iOS)
- `UNIX` - Unix 계열일 때 TRUE (Linux, macOS 포함)

간단한 예시:

```cmake
message(STATUS "System: ${CMAKE_SYSTEM_NAME}")

if(CMAKE_SYSTEM_NAME STREQUAL "Windows")
    add_definitions(-DWINDOWS_BUILD)
    set(PLATFORM_NAME "Windows")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    add_definitions(-DMACOS_BUILD)
    set(PLATFORM_NAME "macOS")
elseif(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    add_definitions(-DLINUX_BUILD)
    set(PLATFORM_NAME "Linux")
else()
    message(FATAL_ERROR "Unsupported OS: ${CMAKE_SYSTEM_NAME}")
endif()
message(STATUS "Building for: ${PLATFORM_NAME}")
```

**핵심 원칙**: 각 OS의 특수한 요구사항을 if문 안에 격리시켜서, 다른 OS 빌드에 영향을 주지 않게 하는 거다. Windows는 특히 따로 놀아서 더더욱 격리가 중요하다.

### 2. 컴파일러별 분기 - 완전히 다른 옵션 체계

CMake의 컴파일러 감지 변수들:

- `CMAKE_CXX_COMPILER_ID` - 컴파일러 종류 (MSVC, GNU, Clang, AppleClang 등)
- `CMAKE_CXX_COMPILER_VERSION` - 컴파일러 버전
- `MSVC` - MSVC인 경우 TRUE

간단한 예시:

```cmake
if(MSVC)
    # MSVC는 완전 다른 옵션 체계
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4 /permissive-")
    message(STATUS "Using MSVC compiler")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    # GCC 전용
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
    message(STATUS "Using GCC compiler")
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    # Clang 전용
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
    message(STATUS "Using Clang compiler")
endif()
```

### 3. 아키텍처별 분기 - 최소한으로만

CMake의 아키텍처 감지 변수들:

- `CMAKE_SYSTEM_PROCESSOR` - CPU 아키텍처 (x86_64, arm64, aarch64 등)
- `CMAKE_SIZEOF_VOID_P` - 포인터 크기로 32/64비트 구분 (4 or 8)

간단한 예시:

```cmake
message(STATUS "Architecture: ${CMAKE_SYSTEM_PROCESSOR}")

if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm|ARM|aarch64")
    set(IS_ARM TRUE)
    message(STATUS "ARM architecture detected")
elseif(CMAKE_SYSTEM_PROCESSOR MATCHES "x86_64|AMD64")
    set(IS_X64 TRUE)
    message(STATUS "x64 architecture detected")
endif()

# 32비트 vs 64비트 확인
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(STATUS "64-bit build")
else()
    message(STATUS "32-bit build")
endif()
```

**핵심 원칙**: 아키텍처별 처리는 최소화하는 게 좋다. 컴파일러가 알아서 최적화하게 놔두는 게 대부분의 경우 더 나은 결과를 준다. 과도한 최적화는 오히려 독이 된다.

### 4. 빌드 옵션 - 유연한 빌드 설정

`option()` 명령으로 빌드 시점에 기능을 켜고 끌 수 있게 만든다:

- `cmake -DUSE_GUI=OFF ..` - GUI 없이 빌드 (도커용)
- `cmake -DUSE_HARDWARE_ACCEL=ON ..` - 하드웨어 가속 활성화 (실제 배포용)

**핵심 원칙**: option()으로 빌드 시점에 기능을 제어한다. 같은 소스코드로 다양한 환경에 맞는 바이너리를 만들 수 있게 하는 거다.

### 5. 지원하지 않는 환경 처리 - 명확한 빌드 실패

지원 안 하는 환경에서는 빌드가 시작도 못하게 막아야 한다. CMake의 `message(FATAL_ERROR)`로 바로 뻗게 만드는 거다.

```cmake
if(WIN32 AND CMAKE_SYSTEM_VERSION VERSION_LESS "10.0")
    message(FATAL_ERROR "Windows 10 이상만 지원합니다")
endif()
```

왜 이렇게 하냐면:

- **명확한 에러 메시지**: "이 환경은 지원 안 돼"라고 바로 때려준다
- **시간 낭비 방지**: 빌드 중간에 뻗는 것보다 처음부터 막는 게 낫다
- **지원 범위 명시**: 어떤 OS, 컴파일러, 버전 지원하는지 코드로 박아둔다

**핵심 원칙**: 임베디드 보드나 특수한 환경에서는 이게 진짜 중요하다. "왜 안 돼요?"라는 질문 받기 전에 "이 보드는 지원 안 합니다"라고 명확히 알려주는 거다.

### 왜 이렇게 해야 하나?

1. **일관성**: 어떤 환경에서든 `cmake -GNinja .. && ninja` 하면 끝이다
2. **유지보수**: 새로운 옵션 추가할 때 한 곳만 수정하면 된다
3. **도커 친화적**: 이미 추상화되어 있으니 도커 이미지 만들 때도 그대로 쓰면 된다
4. **CI/CD 편함**: 각 환경별로 빌드 스크립트 따로 안 만들어도 된다

특히 Windows의 MSVC 때문에 고생하지 말고, 처음부터 분기를 확실히 해두면 나중에 편하다. 가능하면 Windows는 그냥 안 쓰는 게 정신건강에 이로운데, 어쩔 수 없이 써야 한다면 이렇게 격리시켜 놓는 게 답이다.

## 체크포인트

### 잘 추상화되었는지 확인하는 방법

#### ✅ 단일 진입점

- 모든 환경에서 동일한 CMakeLists.txt를 사용하는가?
- `cmake -GNinja .. && ninja` 명령어 하나로 빌드가 되는가?
- 환경별로 별도의 빌드 스크립트가 없는가?

#### ✅ 명확한 분기

- OS별, 컴파일러별 옵션이 if문으로 깔끔하게 분리되어 있는가?
- MSVC 전용 옵션과 GCC/Clang 옵션이 섞여있지 않은가?
- 각 분기의 목적이 주석으로 명확히 표시되어 있는가?

#### ✅ 확장성

- 새로운 OS나 컴파일러 추가가 쉬운가?
- 새로운 빌드 옵션 추가 시 한 곳만 수정하면 되는가?
- 환경별 특수 처리가 격리되어 있는가?

#### ✅ 테스트 가능성

- CI/CD에서 모든 타겟 환경을 쉽게 테스트할 수 있는가?
- 로컬에서도 다른 환경을 시뮬레이션할 수 있는가?
- 크로스 컴파일이 가능한가?

#### ⚠️ 위험 신호들

- "Windows에서만 빌드가 안 돼요" 같은 말이 자주 나온다
- 환경마다 다른 빌드 스크립트를 사용한다
- CMake 파일이 여러 개로 쪼개져 있다
- 새로운 개발자가 빌드하는 데 하루 이상 걸린다

### 실제 경험

Visual SLAM 개발하면서 맥북, Linux 워크스테이션, Windows 데모 PC, ARM 보드까지 전부 지원해야 했는데, 처음엔 각각 빌드 스크립트를 따로 만들었다가 정말 헬게이트를 경험했다. 하나 고치면 네 군데 다 고쳐야 하고, 매번 뭔가 빠뜨려서 특정 환경에서만 빌드가 깨지고...

CMake로 추상화한 다음부터는 정말 편해졌다. 새로운 환경 추가도 if문 하나 추가하면 끝이고, CI/CD 구축도 간단해졌다. 특히 도커 이미지 만들 때도 이미 추상화되어 있으니까 그냥 가져다 쓰면 되더라.
