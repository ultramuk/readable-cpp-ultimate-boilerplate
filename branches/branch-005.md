# BRANCH-005: 코드 품질 자동 검증 시스템 구축하기

## 실습 목표

CMake 빌드 시스템에 clang-format과 clang-tidy를 통합하여 자동화된 정적 검증 프로세스를 구축한다.

## 참고 원리

- ROOT-002: 빌드 프로세스를 명확하게 출력하라
- ROOT-008: 검증 프로세스를 통해 코드의 무결성을 검증하라

## 예상 결과물

다음 구조의 정적 검증 시스템:

```text
your_project/
├── validation/
│   └── CMakeLists.txt           # 검증 도구 설정
├── .clang-format                # 포매팅 규칙 파일
├── .clang-tidy                  # 린팅 규칙 파일
├── library/
│   └── CMakeLists.txt           # 검증 타겟 연결
└── CMakeLists.txt               # validation 서브디렉토리 추가
```

**요구사항 체크리스트:**

- [ ] clang-format과 clang-tidy 도구 자동 검색 및 설정
- [ ] 프로젝트 루트에 .clang-format과 .clang-tidy 설정 파일
- [ ] 빌드 시 자동으로 포매팅과 린팅 검증 수행
- [ ] 검증 결과를 구조화된 형태로 출력
- [ ] 검증 실패 시 빌드 중단 옵션
- [ ] 라이브러리 빌드에 검증 프로세스 통합
- [ ] 개별 파일별 검증 가능

## 필요한 지식

- clang-format 설정 파일 문법
- clang-tidy 체크 규칙 설정
- CMake에서 외부 도구 실행 (find_program)
- add_custom_target과 add_custom_command 사용법
- CMake에서 파일 글로빙 (file GLOB)
- 조건부 빌드 설정

## 실습 과정

1. **검증 도구 자동 검색**
   - 목적: 시스템에 설치된 clang-format과 clang-tidy 자동 찾기
   - 결과물: validation/CMakeLists.txt에 find_program 설정
   - 요구조건: 도구가 없으면 경고 메시지, 있으면 버전 정보 출력
   - 검증기준: CMake 실행 시 검증 도구 검색 결과가 명확히 출력됨

2. **포매팅 규칙 파일 생성**
   - 목적: 프로젝트 전체에 일관된 코드 스타일 적용
   - 결과물: 루트 디렉토리에 .clang-format 파일
   - 요구조건: Modern C++ 스타일 기반, 들여쓰기와 중괄호 규칙 명시
   - 검증기준: 포매터 실행 시 일관된 스타일로 코드 변환

3. **린팅 규칙 파일 생성**
   - 목적: 코드 품질과 잠재적 버그 패턴 자동 검증
   - 결과물: 루트 디렉토리에 .clang-tidy 파일
   - 요구조건: bugprone, modernize 체크 포함, 점진적 강화 가능한 설정
   - 검증기준: 린터 실행 시 코드 품질 이슈 자동 감지

4. **포매팅 검증 타겟 생성**
   - 목적: 빌드 과정에서 코드 포매팅을 자동으로 검증
   - 결과물: format-check와 format-fix 커스텀 타겟
   - 요구조건: 모든 .cpp/.h 파일 대상, 변경사항 감지 및 자동 수정 옵션
   - 검증기준: make format-check로 포매팅 검증, make format-fix로 자동 수정

5. **린팅 검증 타겟 생성**
   - 목적: 빌드 과정에서 코드 품질을 자동으로 검증
   - 결과물: lint-check 커스텀 타겟
   - 요구조건: 모든 소스 파일 대상, 구조화된 린팅 결과 출력
   - 검증기준: make lint-check로 코드 품질 검증, 문제 발견 시 상세 정보 출력

6. **라이브러리 빌드에 검증 통합**
   - 목적: 라이브러리 빌드 시 자동으로 검증 프로세스 실행
   - 결과물: library/CMakeLists.txt에 검증 의존성 추가
   - 요구조건: 라이브러리 빌드 전에 포매팅과 린팅 검증 자동 수행
   - 검증기준: 라이브러리 빌드 시 검증이 먼저 실행되고 통과해야 빌드 진행

7. **검증 결과 출력 시스템**
   - 목적: 검증 과정과 결과를 구조화된 형태로 출력
   - 결과물: 검증 단계별 상태와 결과 메시지 시스템
   - 요구조건: 검증 도구별 실행 상태, 처리 파일 수, 발견된 이슈 수 출력
   - 검증기준: 검증 실행 시 진행상황과 결과가 명확히 표시됨

## 검증 방법

- [ ] 시스템에서 clang-format과 clang-tidy 자동 검색됨
- [ ] .clang-format 파일로 일관된 코드 스타일 적용 가능
- [ ] .clang-tidy 파일로 코드 품질 이슈 자동 감지
- [ ] cmake --build . --target format-check로 포매팅 상태 확인 가능
- [ ] cmake --build . --target format-fix로 자동 포매팅 수정 가능
- [ ] cmake --build . --target lint-check로 코드 품질 검증 가능
- [ ] 라이브러리 빌드 시 검증이 자동으로 먼저 실행됨
- [ ] 검증 실패 시 빌드가 중단되고 명확한 오류 메시지 출력
- [ ] 새로운 환경에서도 검증 도구 자동 설정됨
