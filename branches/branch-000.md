# BRANCH-000: 일관된 폴더 구조로 프로젝트 뼈대 만들기

## 실습 목표

실제 C++ 프로젝트의 기본 폴더 구조를 설계하고 구축한다.

## 참고 원리

- ROOT-000: 프로젝트 구조를 명확하게 정의하라

## 예상 결과물

다음과 같은 C++ 프로젝트 폴더 구조:

```text
프로젝트명/
├── .git/
├── README.md
├── .gitignore
├── library/
│   ├── include/
│   │   └── 프로젝트명/
│   └── source/
├── dependency/
│   ├── internals/
│   └── externals/
├── test/
├── validation/
└── application/
```

**요구사항 체크리스트:**

- [ ] Git으로 관리되는 프로젝트 루트 디렉토리
- [ ] library/include/프로젝트명/ 구조로 헤더 파일 네임스페이스 명시
- [ ] library/source/ 구조로 구현 파일 분리
- [ ] dependency/internals/ - 수정 가능한 종속성 구분
- [ ] dependency/externals/ - 고정된 종속성 구분
- [ ] test/ - 개발용 테스트 공간
- [ ] validation/ - 빌드용 검증 도구 공간
- [ ] application/ - 실행 파일 공간

## 필요한 지식

- Git 기본 명령어 (init, add, commit)
- 터미널에서 폴더와 파일 생성 (mkdir, touch)
- C++ 헤더 파일과 소스 파일의 차이
- 프로젝트 구조의 중요성 이해

## 실습 과정

1. **Git 프로젝트 초기화**
   - 목적: 버전 관리 시스템 구축 및 프로젝트 기반 마련
   - 결과물: Git으로 초기화된 프로젝트 루트 폴더
   - 요구조건: .git 폴더 생성, README.md와 .gitignore 파일 존재
   - 검증기준: `git status` 명령어 실행 시 정상 출력

2. **핵심 라이브러리 구조 생성**
   - 목적: 외부 노출 헤더와 내부 구현의 명확한 분리
   - 결과물: library/include/프로젝트명/ 및 library/source/ 폴더 구조
   - 요구조건: include는 네임스페이스 역할, source는 구현 전용
   - 검증기준: 폴더 경로가 정확히 생성되었는지 확인

3. **종속성 관리 구조 생성**
   - 목적: 독립적인 종속성 관리를 위한 구조 마련
   - 결과물: dependency/internals/ 및 dependency/externals/ 폴더
   - 요구조건: internals는 서브모듈용, externals는 FetchContent용
   - 검증기준: 두 폴더가 dependency 하위에 정확히 생성

4. **개발 지원 구조 생성**
   - 목적: 테스트와 검증 도구의 역할별 분리
   - 결과물: test/ 및 validation/ 폴더
   - 요구조건: test는 개발용, validation은 빌드용으로 명확히 구분
   - 검증기준: 두 폴더가 루트에 정확히 생성

5. **애플리케이션 구조 생성**
   - 목적: 라이브러리를 사용하는 실행 파일들의 독립적 관리
   - 결과물: application/ 폴더
   - 요구조건: 라이브러리와 독립된 애플리케이션 전용 공간
   - 검증기준: application 폴더가 루트에 생성

## 검증 방법

- [ ] 폴더 구조가 다음 트리와 일치하는가

```text
프로젝트명/
├── .git/
├── README.md
├── .gitignore
├── library/
│   ├── include/
│   │   └── 프로젝트명/
│   └── source/
├── dependency/
│   ├── internals/
│   └── externals/
├── test/
├── validation/
└── application/
```

- [ ] 폴더명만 보고 5분 이내에 전체 구조 파악 가능
- [ ] 헤더 경로에서 라이브러리명 확인 가능
- [ ] 종속성 타입별 분리 완료
