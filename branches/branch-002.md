# BRANCH-002: 모던 방식 타겟 기반 라이브러리 생성 모듈 만들기

## 실습 목표

프로젝트의 핵심 라이브러리를 생성하고 관리하는 CMake 모듈을 구축한다.

## 참고 원리

- ROOT-003: 명시적으로 빌드 구조를 작성하라
- ROOT-005: 계층을 통해 모듈을 설명하라 (Modern CMake 타겟 기반)

## 예상 결과물

다음 구조의 라이브러리 빌드 시스템:

```text
your_project/
├── library/
│   ├── CMakeLists.txt      # 라이브러리 빌드 설정
│   ├── include/
│   │   └── your_project/
│   └── source/
└── CMakeLists.txt          # 루트에서 library 서브디렉토리 추가
```

**요구사항 체크리스트:**

- [ ] Modern CMake 타겟 기반 라이브러리 정의
- [ ] 모든 소스 파일을 명시적으로 나열 (file(GLOB) 사용 금지)
- [ ] target_include_directories로 PUBLIC 헤더 경로 설정
- [ ] target_link_libraries로 PRIVATE 종속성 관리
- [ ] 루트 CMakeLists.txt에서 서브디렉토리 연결

## 필요한 지식

- Modern CMake 타겟 기반 접근법
- add_library와 target_* 명령어 패턴
- PUBLIC, PRIVATE, INTERFACE 키워드의 의존성 전파 차이
- CMake 네임스페이스와 alias 개념
- target_link_libraries의 PRIVATE 종속성 관리

## 실습 과정

1. **기본 헤더 파일 생성**
   - 목적: 라이브러리의 외부 인터페이스 정의
   - 결과물: include/your_project/ 하위에 기본 헤더 파일들
   - 요구조건: 자신의 프로젝트에 맞는 헤더 파일들 (예: 헬로 월드 출력 함수라도)
   - 검증기준: 헤더 파일이 올바른 경로에 생성되고 컴파일 가능한 인터페이스 포함

2. **기본 소스 파일 생성**
   - 목적: 헤더 파일에 대응하는 구현 코드 작성
   - 결과물: source/ 하위에 구현 파일들
   - 요구조건: 헤더와 매칭되는 source 파일들 (최소한 헬로 월드라도 구현)
   - 검증기준: 소스 파일이 해당 헤더를 정확히 include하고 실제 빌드 가능

3. **Modern CMake 타겟 정의**
   - 목적: 타겟 중심의 라이브러리 빌드 규칙 정의
   - 결과물: library/CMakeLists.txt 파일
   - 요구조건: add_library로 타겟 생성, 모든 소스 파일 명시적 나열
   - 검증기준: file(GLOB) 사용하지 않고 각 파일을 직접 기재

4. **타겟 속성 설정**
   - 목적: 타겟의 include 디렉토리와 컴파일 속성 정의
   - 결과물: target_include_directories와 target_compile_features 설정
   - 요구조건: PUBLIC으로 include 디렉토리 노출, C++ 표준 설정
   - 검증기준: 다른 타겟에서 라이브러리 헤더 include 가능

5. **PRIVATE 종속성 관리 준비**
   - 목적: 외부 라이브러리를 PRIVATE으로 연결할 수 있는 구조 마련
   - 결과물: target_link_libraries 구조 설정
   - 요구조건: 외부 종속성은 PRIVATE으로 연결하여 내부 구현에만 사용
   - 검증기준: 종속성이 외부로 전파되지 않음

6. **루트 CMakeLists.txt 연결**
   - 목적: 전체 빌드 시스템에서 라이브러리 빌드 포함
   - 결과물: 루트 CMakeLists.txt에 add_subdirectory(library) 추가
   - 요구조건: library 서브디렉토리가 빌드 프로세스에 포함
   - 검증기준: 루트에서 cmake 실행 시 라이브러리도 함께 빌드

## 검증 방법

- [ ] Modern CMake 타겟으로 라이브러리 정의됨
- [ ] target_* 명령어로 타겟 속성 설정됨
- [ ] PRIVATE 종속성이 외부로 전파되지 않음
- [ ] 루트에서 cmake 실행 시 라이브러리 포함 빌드 성공
- [ ] 생성된 라이브러리 파일이 실제로 존재함
- [ ] 최소한 헬로 월드라도 동작하는 함수 구현 완료
- [ ] 새 소스 파일 추가 시 CMakeLists.txt 수정 필요 (명시적 구조 확인)
