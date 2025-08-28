# ROOT-007: 수정 불가능한 외부 라이브러리와 수정 가능한 내부 라이브러리 구분 관리하기

## 핵심 포인트

종속성이라고 다 같은 종속성이 아니다. 관리하다 보니 완전히 다른 두 가지 타입이 보이더라. 하나는 그냥 가져다 쓰기만 하는 것, 하나는 내가 계속 손대야 하는 것. 각자 성격이 다르니 관리 방법도 달라야 한다.

## 경험 스토리

### 종속성 관리하다가 발견한 패턴

프로젝트 내부에서 종속성 관리하는 건 해결했다. 근데 관리하다 보니 이상한 게 보이기 시작했다.

OpenCV, Eigen 같은 건 한 번 버전 정하면 끝이다. 4.5.0 쓴다고 정하면 프로젝트 끝날 때까지 4.5.0이다. 수정할 일도 없고, 그냥 가져다 쓰기만 한다.

반면에 우리 팀이 만든 slam_core, vision_utils 같은 건 완전 달랐다. 메인 프로젝트 개발하면서 이것들도 계속 같이 수정해야 했다. "아, slam_core에 이 기능 추가해야겠네" 하면서 바로 코드 고치고, 다시 메인 프로젝트로 돌아와서 테스트하고.

### FetchContent로 내 프로젝트 관리하려다 빡친 경험

처음엔 단순하게 생각했다. "다 FetchContent로 관리하면 되지 뭐."

```cmake
FetchContent_Declare(
    slam_core
    GIT_REPOSITORY https://github.com/myteam/slam_core.git
    GIT_TAG main
)
```

근데 slam_core 수정할 때마다 지옥이었다:

1. slam_core 레포로 이동
2. 코드 수정
3. 커밋, 푸시
4. 메인 프로젝트로 돌아옴
5. 빌드 폴더 지움 (캐시 때문에)
6. 다시 빌드 (slam_core 다시 다운로드)
7. 테스트
8. 안 되면 1번으로...

한 줄 고치는데 10분씩 걸렸다. 미치는 줄 알았다.

### Submodule로 OpenCV 관리하려다 디스크 터진 경험

그럼 반대로 해보자. 다 submodule로 관리하자.

```bash
git submodule add https://github.com/opencv/opencv.git dependency/opencv
```

OpenCV 레포가 2GB 넘더라. clone 받는 데만 10분. 더 큰 문제는 OpenCV 히스토리가 10년치라 커밋이 수만 개.

팀원들 반응:

- "왜 이렇게 오래 걸려요?"
- "디스크 용량이 부족하대요"
- "OpenCV 수정할 것도 아닌데 왜 다 받아요?"

맞는 말이었다. 우리가 OpenCV 코드 고칠 일이 뭐가 있다고.

### 깨달음: 종속성은 두 가지다

그때 깨달았다. **종속성이 두 종류구나**.

**외부 종속성 (externals)**:

- OpenCV, Eigen, Boost 같은 외부 라이브러리
- 특정 버전 고정해서 쓰는 것들
- 내가 수정할 일 없는 것들
- "그냥 가져다 쓰는" 종속성

**내부 종속성 (internals)**:

- 우리 팀이 관리하는 다른 프로젝트들
- 계속 같이 개발하는 것들
- 수시로 수정해야 하는 것들
- "함께 개발하는" 종속성

성격이 완전 다른데 같은 방법으로 관리하려니 문제가 생긴 거였다.

## 실제 적용 방법

### Externals는 FetchContent로

수정 안 하는 외부 라이브러리는 FetchContent가 답이다.

```cmake
# dependency/externals/opencv.cmake
FetchContent_Declare(
    opencv
    GIT_REPOSITORY https://github.com/opencv/opencv.git
    GIT_TAG 4.5.0  # 딱 고정
    GIT_SHALLOW TRUE  # 히스토리 안 받음
)
```

왜 FetchContent가 맞나:

- 특정 버전만 얕게 클론 (디스크 절약)
- 캐싱되니까 한 번만 받음
- 실수로 수정 못함 (읽기 전용)
- 빌드에 자동 통합

### Internals는 Git Submodule로

같이 개발하는 프로젝트는 submodule이 답이다.

```bash
# dependency/internals/
git submodule add https://github.com/myteam/slam_core.git
cd slam_core
git checkout -b feature/new-api  # 브랜치 작업도 가능
```

왜 submodule이 맞나:

- 바로 수정 가능 (수정하고 바로 테스트)
- 브랜치 작업 가능
- 커밋 연동 (메인 프로젝트가 특정 커밋 가리킴)
- IDE에서 바로 편집

### 실제 워크플로우의 차이

**Externals (OpenCV) 업데이트할 때**:

```cmake
# 그냥 태그만 바꾸면 끝
GIT_TAG 4.5.0 → GIT_TAG 4.6.0
```

빌드하면 알아서 새 버전 받는다. 끝.

**Internals (slam_core) 작업할 때**:

```bash
cd dependency/internals/slam_core
# 바로 수정
vim src/tracker.cpp
# 바로 테스트
cd ../../.. && cmake --build build
# 괜찮으면 커밋
git add . && git commit -m "Fix tracking bug"
git push
# 메인 프로젝트도 업데이트
cd ../../..
git add dependency/internals/slam_core
git commit -m "Update slam_core"
```

코드 수정하고 테스트까지 1분. 예전에 10분 걸리던 게.

### 디렉토리 구조로 명확히 구분

```bash
dependency/
├── externals/       # FetchContent (수정 안 함)
│   ├── opencv.cmake
│   ├── eigen.cmake
│   └── setup.cmake
└── internals/       # Submodules (같이 개발)
    ├── slam_core/   (submodule)
    ├── vision_utils/ (submodule)
    └── .gitmodules
```

폴더만 봐도 "아, 이건 건드리는 거구나, 이건 그냥 쓰는 거구나" 바로 안다.

## 체크포인트

### 잘 적용되었는지 확인하는 방법

#### ✅ 올바른 분류

- 수정 안 하는 외부 라이브러리 → externals (FetchContent)?
- 같이 개발하는 프로젝트 → internals (submodule)?
- 애매한 거 없이 명확히 구분?

#### ✅ 효율적인 워크플로우

- 내부 프로젝트 수정이 빠름? (1분 이내)
- 외부 라이브러리 버전 업데이트 간단함?
- 불필요한 다운로드 없음?

#### ⚠️ 위험 신호들

- FetchContent로 관리하는데 자꾸 수정하고 싶음
- Submodule인데 한 번도 수정 안 함
- 종속성 추가할 때마다 어디 넣을지 고민됨
- 디스크 용량 부족 경고가 뜸

### 실제 경험

이렇게 구분하고 나니 개발 속도가 확 빨라졌다.

slam_core 버그 수정? dependency/internals/slam_core 가서 바로 고침. 1분.
OpenCV 버전 업? cmake 파일에서 태그만 바꿈. 30초.

팀원들 반응도 좋았다:

- "아, externals는 안 건드리는 거군요"
- "internals는 제가 수정해도 되는 거죠?"
- "이제 어디 있는지 바로 찾겠네요"

무엇보다 실수가 줄었다. 예전엔 OpenCV 소스 실수로 건드려서 빌드 깨지고 그랬는데, 이제 그런 일 없다. FetchContent로 관리하니까 수정 자체가 안 되거든.

종속성 타입을 구분하니까 각자에게 맞는 최적의 방법을 쓸 수 있게 됐다. 그냥 다 똑같이 관리하려던 예전이 얼마나 비효율적이었는지 이제 안다.
