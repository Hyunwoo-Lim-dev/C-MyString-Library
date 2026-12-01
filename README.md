# C-MyString-Library

> 2026학년도 2학기 C프로그래밍 기말 프로젝트 (주제 9: 커스텀 문자열 라이브러리 구현)
> C언어 표준 라이브러리(`<string.h>`)의 핵심 문자열 처리 함수 10종을 포인터와 배열 인덱스, 널 종료 문자(`'\0'`) 원리만으로 직접 설계·구현하고, 표준 함수와 1:1 기능 동일성을 검증한 프로젝트입니다.

# 1. 프로젝트 기본 정보
과목명: C프로그래밍 (담당교수: 서동만 교수님)
작성자 및 소유권: 임현우 (대구가톨릭대학교 컴퓨터소프트웨어학부 1학년, 학번: 26123541)
선정 주제: `<string.h>` 대체 커스텀 문자열 라이브러리 `my_string.h` 구현 및 검증
개발 환경: macOS / Visual Studio Code / GCC Compiler / Git & GitHub

# 2. 프로젝트 주제 선정 이유
1. 임베디드 및 스토리지 시스템 SW 기초 역량 확보 (진로 연계): 
   향후 시스템 소프트웨어 및 스토리지(SSD) 펌웨어 분야 개발자를 목표로 공부하면서, 운영체제나 무거운 표준 라이브러리에 의존하지 않고 메모리 경계를 직접 통제하는 저수준 C 프로그래밍 역량이 필수적이라는 점을 깨달았습니다. 펌웨어 환경에서 빈번히 발생하는 고정 길이 버퍼 복사(`strncpy`), 상태 로그 결합(`strncat`), 제어 문자열 및 구분자 파싱(`strstr`, `strspn`, `strcspn`)을 직접 바닥부터 구현해 보며 메모리 안전성과 경계 조건 처리 감각을 익히기 위해 본 주제를 선정했습니다.
2. 문자열 처리의 내부 메커니즘 이해:  
   평소 당연하게 호출하던 `<string.h>` 함수들이 내부적으로 널 문자(`'\0'`)를 어떻게 탐지하고 포인터 주소를 어떻게 이동시키는지 직접 구현해 봄으로써, 1학년 과정에서 배운 배열과 포인터 개념을 실제 라이브러리 단위로 체화하고자 했습니다.

# 3. 관련 연구 (표준 `<string.h>` 분석 및 구현 범위 설정)
표준 `<string.h>` 헤더는 크게 **복사(Copy), 병합(Concatenation), 비교(Comparison), 탐색(Search), 길이/메모리 제어 기능으로 구성됩니다. 본 프로젝트에서는 단순 전체 복사(`strcpy`)보다 버퍼 크기 제한과 포인터 위치 탐색이 요구되어 구현 난이도가 높은 8개 함수를 기본 대상으로 선정하고, 가산점 기준을 충족하기 위해 기초 함수 2종을 추가하여 총 10개 함수를 설계했습니다.

기본 구현 대상 (난이도 중/상 8종): `my_strncpy`, `my_strncat`, `my_strncmp`, `my_strchr`, `my_strrchr`, `my_strstr`, `my_strspn`, `my_strcspn`
추가 구현 대상 (기초 2종): `my_strlen`, `my_strcmp`

# 4. 프로그램의 설계

4.1 파일 모듈화 구조
선언부, 구현부, 검증부를 분리하여 실제 C 라이브러리와 동일한 구조로 설계했습니다.


C-MyString-Library/
my_string.h   // 10개 함수 원형 선언 및 중복 포함 방지 헤더 가드(#ifndef)
my_string.c   // 배열 인덱스 및 포인터 연산 기반 10개 함수 구현부
main.c        // 표준 <string.h>와 my_string.h의 출력 결과 1:1 비교 검증 코드
README.md     //프로젝트 보고서 (선정 이유, 설계, 구현, 결과 분석 및 참고문헌)


4.2 핵심 설계 원칙
네임스페이스 충돌 방지: 표준 `<string.h>` 함수와 동시에 호출하여 결과를 대조할 수 있도록 모든 함수명 앞에 `my_`를 적용했습니다.
원본 문자열 보호 (`const` 명시): 길이 계산, 비교, 탐색처럼 데이터를 읽기만 하는 매개변수는 `const char*`로 선언하여 함수 내부에서 원본 데이터가 수정되는 실수를 컴파일 단계에서 차단했습니다.
표준 반환 규약 준수: 탐색 계열 함수(`my_strchr`, `my_strrchr`, `my_strstr`)는 일치하는 문자의 메모리 주소(`char*`)를 반환하고, 대상이 없을 경우 `NULL`을 반환하도록 표준 명세와 동일하게 설계했습니다.

# 5. 프로그램의 구현

| 분류 | 구현 함수 원형 | 핵심 구현 알고리즘 |
| :--- | :--- | :--- |
| 복사 | `char* my_strncpy(char* destination, const char* source, int num)` | 최대 `num`개 문자를 복사한 뒤, `source` 길이가 `num`보다 짧으면 남은 공간을 `'\0'`으로 패딩 |
| 병합 | `char* my_strncat(char* destination, const char* source, int num)` | `my_strlen(destination)`으로 끝 위치를 찾은 뒤 `num`개 문자를 이어 붙이고 끝에 `'\0'` 추가 |
| 비교 | `int my_strcmp(const char* str1, const char* str2)` | 두 문자열을 순차 비교하다가 다른 문자가 나오면 즉시 ASCII 코드 차이(`str1[i] - str2[i]`) 반환 |
| 비교 | `int my_strncmp(const char* str1, const char* str2, int num)` | 앞에서부터 최대 `num`개까지만 비교하며, `num`개 이내에서 모두 일치 시 `0` 반환 |
| 탐색 | `char* my_strchr(const char* str, int character)` | 문자열 시작부터 순회하며 `character`와 처음 일치하는 위치의 주소(`&str[i]`) 즉시 반환 |
| 탐색 | `char* my_strrchr(const char* str, int character)` | 문자열 끝까지 순회하며 일치할 때마다 `last_found` 포인터를 갱신하여 마지막 위치 반환 |
| 탐색 | `char* my_strstr(const char* str1, const char* str2)` | 이중 반복문으로 `str1`의 각 시작점마다 `str2` 전체가 연속 일치하는지 검사 후 시작 주소 반환 |
| 탐색 | `int my_strspn(const char* str1, const char* str2)` | `str1`의 앞부분에서 `str2` 집합에 포함된 문자들로만 연속된 최대 길이 카운트 |
| 탐색 | `int my_strcspn(const char* str1, const char* str2)` | `str1`에서 `str2` 집합의 문자가 처음 등장하기 전까지의 글자 수 카운트 |
| 길이 | `int my_strlen(const char* str)` | `str[count] != '\0'` 조건을 만족할 때까지 인덱스를 증가시켜 순수 문자열 길이 반환 |

# 6. 프로그램의 동작과 결과

6.1 컴파일 및 실행 명령어
```bash
gcc main.c my_string.c -o test
./test
```

6.2 표준 `<string.h>` vs `my_string.h` 실행 결과 비교
`main.c`에서 스토리지 모델명 파싱 및 로그 문자열 검증 시나리오를 실행한 결과, 10개 함수 모두 표준 `<string.h>`와 완전히 동일한 출력값을 반환함을 확인했습니다.

```text
=== string.h vs my_string.h 기능 비교 테스트 ===

[1] strlen 비교: 표준=16, 내함수=16
[2] strcmp 비교: 표준=1, 내함수=1

[3] strncpy 결과: 표준=SK_HYNIX, 내함수=SK_HYNIX
[4] strncmp 비교: 표준=0, 내함수=0

[5] strncat 결과: 표준=STATUS:PASS, 내함수=STATUS:PASS

[6] strchr 결과: 표준=_HYNIX_SSD_P41, 내함수=_HYNIX_SSD_P41
[7] strrchr 결과: 표준=_P41, 내함수=_P41

[8] strstr 결과: 표준=TEMP=45C,HEALTH:99%, 내함수=TEMP=45C,HEALTH:99%

[9] strspn 결과: 표준=4, 내함수=4
[10] strcspn 결과: 표준=4, 내함수=4
```

<img width="1440" height="442" alt="스크린샷 2026-12-01 오후 10 38 15" src="https://github.com/user-attachments/assets/ab1f1ea6-4b5f-40c8-be89-2fca559984df" />

# 7. 결과 분석 및 토의
1. 버퍼 경계와 널 패딩(`'\0'`) 처리의 중요성:
   `my_strncpy` 구현 초기, 원본 문자열(`source`)이 `num`보다 짧을 때 남은 공간을 `'\0'`으로 채우지 않아 잔여 쓰레기 값이 출력되는 문제를 겪었습니다. 표준 명세를 다시 확인하여 두 번째 `while (i < num)` 루프로 남은 칸에 널 패딩을 추가함으로써 버그를 해결했고, 문자열 끝 처리 하나가 전체 메모리 안정성에 직결된다는 점을 확인했습니다.
2. 탐색 방향에 따른 포인터 제어 방식 차이:
   `my_strchr`은 첫 번째 일치 지점을 찾는 즉시 `return`하여 불필요한 순회를 줄였으나, `my_strrchr`은 마지막 등장 위치를 찾아야 하므로 `last_found` 변수에 주소를 계속 덮어쓰며 문자열 끝까지 탐색하도록 설계하여 정확한 역방향 탐색 결과를 얻었습니다.
3. 한계점 및 향후 개선 방향:
   현재 구현된 복사·병합 함수는 호출자가 충분한 크기의 `destination` 버퍼를 할당했다는 전제하에 동작합니다. 향후 실제 펌웨어 및 시스템 개발 수준에 맞춰 대상 버퍼의 전체 크기까지 인자로 받아 버퍼 오버플로우를 원천 차단하는 보안 함수(`strlcpy`, `strncpy_s` 방식)로 확장할 계획입니다.

#8. 참고문헌 및 저작권 명시
참고문헌:
  1. 위키백과, "string.h", http://ko.wikipedia.org/wiki/String.h
  2. 2026학년도 2학기 C프로그래밍 수업 교재 및 강의자료 (배열, 문자열, 포인터, 헤더 모듈화)
  저작권 및 소유권 안내:
  본 저장소의 모든 소스코드(`my_string.h`, `my_string.c`, `main.c`)와 프로젝트 문서는 작성자 본인(임현우, 학번: 26123541)이 직접 설계 및 작성하였으며, 모든 저작권을 소유하고 있습니다.
