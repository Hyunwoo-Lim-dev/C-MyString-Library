#include <stdio.h>
#include <string.h>    // 표준 문자열 함수(결과 비교 기준용)
#include "my_string.h" // 직접 구현한 커스텀 문자열 라이브러리

int main(void) {
    printf("=== string.h vs my_string.h 기능 비교 테스트 ===\n\n");

    // 1. 문자열 길이(strlen) 및 전체 비교(strcmp) 테스트
    char model1[] = "SK_HYNIX_SSD_P41";
    char model2[] = "SK_HYNIX_SSD_P31";
    printf("[1] strlen 비교: 표준=%d, 내함수=%d\n", (int)strlen(model1), my_strlen(model1));
    printf("[2] strcmp 비교: 표준=%d, 내함수=%d\n\n", strcmp(model1, model2), my_strcmp(model1, model2));

    // 2. 길이 제한 복사(strncpy) 및 부분 비교(strncmp) 테스트
    char copy1[20] = {0};
    char copy2[20] = {0};
    strncpy(copy1, model1, 8);
    my_strncpy(copy2, model1, 8);
    printf("[3] strncpy 결과: 표준=%s, 내함수=%s\n", copy1, copy2);
    printf("[4] strncmp 비교: 표준=%d, 내함수=%d\n\n",
           strncmp(model1, model2, 12), my_strncmp(model1, model2, 12));

    // 3. 문자열 이어 붙이기(strncat) 테스트
    char log1[50] = "STATUS:";
    char log2[50] = "STATUS:";
    strncat(log1, "PASS_ALL_TESTS", 4);
    my_strncat(log2, "PASS_ALL_TESTS", 4);
    printf("[5] strncat 결과: 표준=%s, 내함수=%s\n\n", log1, log2);

    // 4. 특정 문자(strchr, strrchr) 및 부분 문자열(strstr) 탐색 테스트
    printf("[6] strchr 결과: 표준=%s, 내함수=%s\n",
           strchr(model1, '_'), my_strchr(model1, '_'));
    printf("[7] strrchr 결과: 표준=%s, 내함수=%s\n\n",
           strrchr(model1, '_'), my_strrchr(model1, '_'));

    char ssd_log[] = "BLOCK:102,TEMP=45C,HEALTH:99%";
    printf("[8] strstr 결과: 표준=%s, 내함수=%s\n\n",
           strstr(ssd_log, "TEMP="), my_strstr(ssd_log, "TEMP="));

    // 5. 허용 문자(strspn) 및 구분자(strcspn) 길이 계산 테스트
    char block_num[] = "1024_SECTOR";
    printf("[9] strspn 결과: 표준=%d, 내함수=%d\n",
           (int)strspn(block_num, "0123456789"), my_strspn(block_num, "0123456789"));
    printf("[10] strcspn 결과: 표준=%d, 내함수=%d\n",
           (int)strcspn(block_num, "_"), my_strcspn(block_num, "_"));

    return 0;
}
