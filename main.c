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
}
