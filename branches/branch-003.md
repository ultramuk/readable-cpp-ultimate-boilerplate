# BRANCH-003: 외부 라이브러리 자동 다운로드 시스템 구축하기

## 실습 목표

CMake FetchContent를 사용하여 외부 라이브러리를 프로젝트 내부에서 관리하는 시스템을 구축한다.

## 참고 원리

- ROOT-002: 빌드 프로세스를 명확하게 출력하라
- ROOT-006: 외부 종속성은 프로젝트 내부에서 관리하라
- ROOT-007: 외부 종속성의 타입에 맞는 관리 방법을 사용하라

## 예상 결과물

다음 구조의 외부 종속성 관리 시스템:

```text
your_project/
├── dependency/
│   └── externals/
│       ├── {external_library_1}/
│       │   └── CMakeLists.txt
│       ├── {external_library_2}/
│       │   └── CMakeLists.txt
│       └── CMakeLists.txt        # externals 전체 관리
├── library/
│   └── CMakeLists.txt            # 외부 종속성 연결
└── CMakeLists.txt                # externals 서브디렉토리 추가
```

**요구사항 체크리스트:**

- [ ] 종속성별 개별 폴더 및 CMakeLists.txt 관리
- [ ] CMake FetchContent 기반 외부 종속성 관리
- [ ] 종속성별 버전 고정 (GIT_TAG 명시)
- [ ] 외부 종속성 다운로드 정보 구조화된 출력
- [ ] 프로젝트 내부 빌드 디렉토리에 외부 라이브러리 다운로드
- [ ] 라이브러리에서 PRIVATE으로 외부 종속성 연결
- [ ] 시스템 전역 설치 없이 독립적 빌드 가능

## 필요한 지식

- CMake FetchContent 모듈 사용법
- GIT_REPOSITORY와 GIT_TAG 개념
- target_link_libraries의 PRIVATE 연결
- Modern CMake 타겟 기반 종속성 관리
- 종속성 버전 관리의 중요성

## 실습 과정

1. **개별 종속성 폴더 및 CMakeLists.txt 생성**
   - 목적: 각 외부 라이브러리를 독립적으로 관리
   - 결과물: dependency/externals/{external_library}/CMakeLists.txt 파일들
   - 요구조건: 종속성마다 독립된 폴더와 전용 CMakeLists.txt
   - 검증기준: 각 종속성이 완전히 분리되어 독립적 관리 가능

2. **종속성별 FetchContent 설정**
   - 목적: 각 종속성 폴더에서 해당 라이브러리만 관리
   - 결과물: 개별 CMakeLists.txt에 FetchContent_Declare와 MakeAvailable
   - 요구조건: 라이브러리 이름, 저장소, 버전을 해당 폴더에서만 정의
   - 검증기준: 종속성별로 독립적인 다운로드 및 빌드 가능

3. **externals 통합 관리**
   - 목적: 모든 개별 종속성 폴더들을 하나로 통합
   - 결과물: dependency/externals/CMakeLists.txt 파일
   - 요구조건: 각 종속성 폴더를 add_subdirectory로 포함
   - 검증기준: externals 전체가 하나의 빌드 단위로 동작

4. **종속성 정보 출력 시스템**
   - 목적: 어떤 외부 라이브러리를 어떤 버전으로 가져왔는지 명확히 출력
   - 결과물: 종속성 다운로드 시 구조화된 정보 출력
   - 요구조건: 라이브러리명, 저장소, 태그, 경로 정보를 섹션별로 정리
   - 검증기준: CMake 실행 시 종속성 정보가 명확하게 출력됨

5. **버전 고정 및 관리**
   - 목적: 외부 라이브러리 버전을 명시적으로 고정
   - 결과물: 각 라이브러리별 GIT_TAG 설정
   - 요구조건: 특정 커밋 해시 또는 태그로 버전 고정
   - 검증기준: 동일한 환경에서 항상 같은 버전 다운로드

6. **라이브러리에 PRIVATE 연결**
   - 목적: 메인 라이브러리에서 외부 종속성을 내부적으로만 사용
   - 결과물: library/CMakeLists.txt에 target_link_libraries PRIVATE 추가
   - 요구조건: 외부 종속성이 라이브러리 사용자에게 노출되지 않음
   - 검증기준: 라이브러리를 사용하는 코드에서 외부 종속성 직접 접근 불가

7. **빌드 순서 최적화**
   - 목적: 외부 종속성을 라이브러리보다 먼저 빌드하여 의존성 해결
   - 결과물: 올바른 add_subdirectory 순서 설정
   - 요구조건: 외부 종속성 → 라이브러리 → 애플리케이션 순서
   - 검증기준: 루트에서 cmake 실행 시 종속성부터 순서대로 빌드

## 검증 방법

- [ ] 각 외부 종속성이 독립된 폴더에서 관리됨
- [ ] CMake 실행 시 종속성 정보가 구조화되어 출력됨
- [ ] 새로운 환경에서 git clone 후 바로 빌드 성공
- [ ] 외부 라이브러리가 build/_deps/ 디렉토리에 다운로드됨
- [ ] 시스템에 라이브러리 설치 없이도 빌드 가능
- [ ] 라이브러리에서 외부 종속성을 PRIVATE으로 사용 가능
- [ ] 동일한 버전의 외부 라이브러리로 일관된 빌드 결과
- [ ] 다른 프로젝트와 종속성 충돌 없음
