# ROOT-005: 폴더 계층 구조로 코드 의존성과 역할 명확히 표현하기

## 핵심 포인트

파일명을 길게 늘어뜨리지 말고 폴더 계층으로 의미를 분리해라. `sift_feature_detector.cpp` 같은 긴 파일명은 사람마다 조합이 제멋대로 나오고 인지부조화를 야기한다. 대신 `feature/sift/detector.cpp` 같은 계층 구조로 만들면 탑다운 방식으로 위치가 명확해지고, 같은 레벨 파일들의 공통점을 직관적으로 파악할 수 있다. 여기에 네임스페이스까지 매칭시키면 코드에서 파일 찾는 시간이 획기적으로 줄어든다. 클래스명은 뭐하는지 명확하게 하고, 알고리즘 이름은 네임스페이스로 분리한다.

## 경험 스토리

### 파일명 지옥의 시작

처음에는 파일명으로 모든 걸 설명하려고 했다. 정말 단순한 접근이었다.

`sift_feature_detector.cpp`, `surf_feature_detector.cpp`, `orb_feature_detector.cpp`...

이런 식으로 파일명이 계속 길어졌다. 처음엔 "명확하잖아? 파일명만 봐도 뭔지 알겠네" 이렇게 생각했는데, 프로젝트가 커지면서 진짜 헬게이트가 열렸다.

### 조합의 혼란

가장 큰 문제는 사람마다 파일명 조합이 제멋대로 나온다는 거였다. 내가 `sift_feature_detector.cpp`로 만들었는데, 다른 팀원은 `feature_detector_sift.cpp`로 만드는 거다. 또 다른 놈은 `detector_sift_feature.cpp`로 만들고...

"어? SIFT 디텍터 어디 있지?" 하면 각자 다른 방식으로 찾고 있었다. 누구는 sift로 시작하는 파일 찾고, 누구는 detector로 시작하는 파일 찾고, 누구는 feature로 시작하는 파일 찾고...

### utils 폴더의 함정

더 심각한 문제는 애매한 파일들을 죄다 `utils`나 `common` 폴더에 때려넣는 거였다. 파일명도 길고, 분류도 애매하니까 "일단 utils에 박자"가 내 모토였다.

카메라 캘리브레이션도 utils, 포인트클라우드 처리도 utils, 매트릭스 계산하는 것도 utils... 완전 무질서한 상태였다. `utils` 폴더 열면 수십 개 파일이 아무 규칙 없이 들어있고, 파일명만 봐서는 뭐하는 놈인지 전혀 알 수 없었다.

"이거 SIFT인가? Feature인가? Detector인가?" 파일명만 보고는 핵심을 파악하기 어려웠다. 더군다나 비슷한 기능을 하는 파일들끼리 묶어서 보기도 힘들었다.

### IDE 없이 개발하는 지옥

가장 힘들었던 건 인텔리센스 못 쓰는 환경에서 개발할 때였다. 로봇 실제 하드웨어에서 직접 개발하거나, 원격 서버에서 vim으로만 개발해야 하는 경우가 현업에서는 꽤 자주 있다.

F12로 정의로 점프? 꿈도 꾸지 마라. 자동완성? 그런 거 없다. 오직 폴더 구조와 파일명에 의존해서 원하는 코드를 찾아야 한다.

이런 상황에서 `sift_feature_detector_optimized_version_v2.cpp` 같은 파일명들이 있으면 정말 답답하다. ls 명령어로 파일 목록 보면서 "이게 뭐하는 파일인지" "어디에 있는 건지" 파악하느라 시간만 날린다.

### 계층 구조의 깨달음

어느 날 오픈소스 프로젝트들을 뜯어보다가 깨달았다. 얘네들은 파일명을 길게 안 만들더라. 대신 폴더로 계층을 나눠놨다.

```bash
vision/
├── feature/
│   ├── detector/
│   │   ├── sift.cpp
│   │   └── surf.cpp
│   └── descriptor/
│       ├── sift.cpp
│       └── surf.cpp
└── tracking/
    ├── optical_flow.cpp
    └── particle_filter.cpp
```

"아, 이렇게 하는 구나!" 그때 확실히 깨달았다. 파일명으로 모든 걸 설명하려고 하지 말고, 폴더 구조로 의미를 분리하는 게 훨씬 직관적이다.

### 구조 개선의 효과

계층 구조로 바꾸고 나니까 진짜 신세계였다.

첫째, **탑다운 방식으로 위치가 명확해졌다**. `feature/detector/sift.cpp` 이렇게 보면 "아, 이거 feature 관련이고, 그 중에서도 detector고, 그 중에서도 SIFT구나" 바로 파악된다.

둘째, **일관성이 자연스럽게 생겼다**. 새로운 feature detector 만들 때 당연히 `feature/detector/` 폴더에 만들게 된다. 조합이 제멋대로 나올 일이 없다.

셋째, **같은 레벨 파일들의 공통점을 직관적으로 알 수 있다**. `feature/detector/` 폴더에 있는 파일들은 당연히 같은 입력과 출력을 가질 거라고 직감할 수 있다.

### 네임스페이스까지 매칭한 완전체

여기서 한 걸음 더 나아가서 네임스페이스까지 폴더 구조와 매칭시켰다.

```cpp
namespace feature {
    namespace detector {
        class SIFT { /* ... */ };
    }
}
```

이렇게 하니까 코드에서 작업하다가 특정 파일 찾아야 할 때 직관적으로 바로 접근 가능했다. `feature::sift::Detector` 보면 "아, `feature/sift/detector.cpp`에 있겠네" 바로 알 수 있다.

인텔리센스 없는 환경에서도 구조 서칭하는 시간이 획기적으로 줄었다. 폴더 구조만 봐도 어디에 뭐가 있는지 직관적으로 파악 가능하니까.

## 실제 적용 방법

계층적 파일 구조는 단순히 정리를 위한 게 아니다. 이거 제대로 안 하면 프로젝트가 커질수록 파일 찾는 시간이 기하급수적으로 늘어난다.

### 계층 분리의 핵심 원칙

파일명을 길게 만들지 말고, 의미별로 폴더 계층을 나눠서 탑다운 방식으로 구조를 잡는다. 각 계층은 명확한 책임을 가지고, 같은 레벨 파일들은 비슷한 역할을 수행한다.

### 1. utils 폴더 없애기

가장 먼저 해야 할 일은 `utils`, `common`, `misc` 같은 뭉뚱그린 폴더를 없애는 거다. 이런 폴더들은 제대로 된 분류를 포기했다는 증거다.

#### 잘못된 방식 - 파일명으로 모든 걸 설명

```bash
source/
├── sift_feature_detector.cpp
├── surf_feature_detector.cpp
├── orb_feature_detector.cpp
├── sift_feature_descriptor.cpp
├── surf_feature_descriptor.cpp
├── brief_feature_descriptor.cpp
├── flann_feature_matcher.cpp
├── brute_force_feature_matcher.cpp
├── lucas_kanade_optical_flow_tracker.cpp
├── horn_schunck_optical_flow_tracker.cpp
└── basic_particle_filter_tracker.cpp
```

**문제점**:

- 파일명 조합이 사람마다 제멋대로 나온다
- 파일 찾을 때 어떤 순서로 검색해야 할지 헷갈린다
- 같은 기능군끼리 묶어서 보기 어렵다
- 새로운 파일 만들 때 네이밍이 일관성 없게 된다

#### 올바른 방식 - 계층적 폴더 구조

```bash
source/vision/feature/
├── detector/
│   ├── sift.cpp      # SIFT 특징점 검출
│   ├── surf.cpp      # SURF 특징점 검출
│   └── orb.cpp       # ORB 특징점 검출
├── descriptor/
│   ├── sift.cpp      # SIFT 기술자 생성
│   ├── surf.cpp      # SURF 기술자 생성
│   └── brief.cpp     # BRIEF 기술자 생성
└── matcher/
    ├── flann.cpp     # FLANN 기반 매칭
    └── brute_force.cpp # 무차별 대입 매칭
```

**장점**:

- 폴더 구조만 봐도 기능 분류가 직관적으로 파악됨
- 같은 레벨 파일들은 당연히 비슷한 입력/출력을 가질 거라고 예상 가능
- 새로운 detector 추가할 때 당연히 `detector/` 폴더에 넣게 됨
- 탑다운 방식으로 원하는 기능을 쉽게 찾을 수 있음

### 2. 네임스페이스와 폴더 구조 매칭

폴더 구조와 네임스페이스를 일대일로 매칭시켜서 코드와 파일 위치의 일관성을 유지한다.

#### 폴더 구조와 네임스페이스 매칭

```cpp
// source/vision/feature/sift/detector.cpp
namespace vision {
namespace feature {
namespace sift {

class Detector {
public:
    std::vector<cv::KeyPoint> detect(const cv::Mat& image);
};

} // namespace sift
} // namespace feature
} // namespace vision
```

```cpp
// source/vision/optical_flow/lucas_kanade/tracker.cpp
namespace vision {
namespace optical_flow {
namespace lucas_kanade {

class Tracker {
public:
    void track(const cv::Mat& prev, const cv::Mat& curr, 
               std::vector<cv::Point2f>& points);
};

} // namespace lucas_kanade
} // namespace optical_flow
} // namespace vision
```

**사용할 때의 직관성**:

```cpp
// 코드에서 이렇게 쓰면
vision::feature::sift::Detector sift_detector;
vision::optical_flow::lucas_kanade::Tracker lk_tracker;

// 바로 이 파일들 위치를 알 수 있다
// source/vision/feature/sift/detector.cpp
// source/vision/optical_flow/lucas_kanade/tracker.cpp
```

### 3. 계층별 책임 분리 원칙

각 계층은 명확한 책임을 가지고, 같은 레벨의 파일들은 비슷한 역할을 수행한다.

#### 기능별 계층 책임

```bash
vision/feature/detector/     # 입력: 이미지, 출력: 특징점 좌표
vision/feature/descriptor/   # 입력: 이미지+특징점, 출력: 기술자 벡터
vision/feature/matcher/      # 입력: 기술자들, 출력: 매칭 결과

vision/tracking/optical_flow/    # 입력: 연속 이미지, 출력: 움직임 벡터
vision/tracking/particle_filter/ # 입력: 관측값, 출력: 상태 추정

slam/frontend/  # 입력: 센서 데이터, 출력: 상대 포즈
slam/backend/   # 입력: 제약조건, 출력: 최적화된 궤적
slam/mapping/   # 입력: 포즈+센서, 출력: 지도
```

이렇게 하면 새로운 기능 추가할 때도 "이거 어디에 넣어야 하지?" 고민할 필요 없다. 입력과 출력을 보면 어느 계층에 속하는지 자명하다.

### 4. 인텔리센스 없는 환경에서의 효과

현업에서는 생각보다 인텔리센스나 F12 점프 못 쓰는 상황이 자주 있다.

#### 실제 상황들

```bash
# 원격 서버에서 vim으로만 개발
ssh robot@192.168.1.100
vim source/vision/feature/detector/sift.cpp

# 임베디드 보드에서 직접 디버깅
# IDE 없이 gdb로만 디버깅하면서 소스 찾아야 함

# 컨테이너 환경에서 최소 도구만 사용
docker exec -it slam_container /bin/bash
find . -name "*sift*"  # 이런 식으로 찾아야 함
```

**계층 구조의 위력**:

```bash
# 네임스페이스 보고 바로 파일 위치 유추 가능
grep -r "vision::feature::detector::SIFT" .
# -> source/vision/feature/detector/sift.cpp에 있겠네

# 폴더 구조로 관련 파일들 한번에 파악
ls source/vision/feature/detector/
# sift.cpp surf.cpp orb.cpp
# -> 이 세 개가 비슷한 기능 하겠네

# 상위 폴더로 올라가면서 전체 맥락 파악
ls source/vision/feature/
# detector/ descriptor/ matcher/
# -> feature 처리 전체 파이프라인이 보이네
```

### 5. 일관성 있는 확장 전략

새로운 기능 추가할 때도 기존 구조를 자연스럽게 따라가게 된다.

#### 새로운 알고리즘 추가 예시

```bash
# 새로운 특징점 검출기 추가할 때
source/vision/feature/detector/
├── sift.cpp
├── surf.cpp
├── orb.cpp
└── akaze.cpp        # 새로 추가 - 당연히 여기에 들어감

# 새로운 추적 알고리즘 추가할 때
source/vision/tracking/
├── optical_flow/
├── particle_filter/
└── kalman_filter/   # 새로 추가 - 당연히 여기에 들어감
    ├── tracker.cpp
    └── state_estimator.cpp
```

**네임스페이스도 자동으로 일관성 유지**:

```cpp
// 새로운 AKAZE 검출기
namespace vision {
namespace feature {
namespace akaze {
    class Detector { /* ... */ };
}}}

// 새로운 칼만 필터 추적기
namespace vision {
namespace tracking {
namespace kalman_filter {
    class Tracker { /* ... */ };      // 명확한 기능 설명
    class StateEstimator { /* ... */ }; // 상태 추정기라는 걸 명확히
}}}
```

### 왜 이렇게 해야 하나?

1. **직관적 탐색**: 폴더 구조만 봐도 어디에 뭐가 있는지 바로 알 수 있다
2. **일관성 보장**: 새로운 기능 추가할 때도 자연스럽게 올바른 위치에 배치됨
3. **인지부조화 제거**: 파일명 조합이 제멋대로 나올 가능성을 원천 차단
4. **도구 독립성**: IDE나 인텔리센스 없어도 구조 파악이 쉬움
5. **팀 협업 개선**: 모든 팀원이 동일한 방식으로 파일을 찾고 배치함

## 체크포인트

### 잘 적용되었는지 확인하는 방법

#### ✅ 직관적 구조

- 폴더명만 봐도 어떤 기능들이 들어있는지 바로 알 수 있는가?
- 새로운 기능 추가할 때 어디에 넣어야 할지 고민하지 않아도 되는가?
- 같은 폴더에 있는 파일들이 비슷한 역할을 수행하는가?

#### ✅ 네임스페이스 일관성

- 폴더 구조와 네임스페이스가 일대일로 매칭되는가?
- 코드에서 네임스페이스만 보고 파일 위치를 유추할 수 있는가?
- 새로운 클래스 만들 때 네임스페이스가 자동으로 결정되는가?

#### ✅ 계층별 책임 분리

- 각 계층이 명확한 입력과 출력을 가지는가?
- 같은 레벨 파일들이 비슷한 인터페이스를 가지는가?
- 상위 폴더로 올라가면서 추상화 레벨이 높아지는가?

#### ⚠️ 위험 신호들

- 파일명이 언더스코어나 하이픈으로 길게 연결되어 있다
- 비슷한 기능인데 다른 폴더에 흩어져 있다
- 새로운 파일 만들 때 "어디에 넣지?" 고민하게 된다
- 팀원마다 파일 배치 방식이 다르다
- 인텔리센스 없으면 파일 찾기 어렵다

### 실제 경험

이 구조 적용하고 나서 파일 찾는 시간이 진짜 획기적으로 줄었다. 예전엔 "SIFT 관련 코드 어디 있지?" 하면서 grep으로 온 프로젝트 뒤졌는데, 이제는 `source/vision/feature/detector/sift.cpp` 바로 간다.

특히 원격 개발이나 임베디드 환경에서 진가를 발휘한다. vim으로만 개발할 때도 폴더 구조가 직관적이라 금방 원하는 파일 찾을 수 있다.

팀원들도 "이거 어디에 만들어야 하나요?" 같은 질문이 거의 사라졌다. 새로운 optical flow 알고리즘 만들면 당연히 `vision/tracking/optical_flow/`에 넣고, 새로운 feature detector 만들면 당연히 `vision/feature/detector/`에 넣는다.

가장 좋은 건 코드 리뷰할 때다. 파일 경로만 봐도 "아, 이거 feature detection 관련 수정이구나" "이거 SLAM backend 최적화네" 바로 맥락 파악이 된다.
