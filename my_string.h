#ifndef MY_STRING_H
#define MY_STRING_H

// 문자열 복사 및 병합 함수
char* my_strncpy(char* destination, const char* source, int num);
char* my_strncat(char* destination, const char* source, int num);

// 문자열 비교 함수
int my_strcmp(const char* str1, const char* str2);
int my_strncmp(const char* str1, const char* str2, int num);

// 문자 및 부분 문자열 탐색 함수
char* my_strchr(const char* str, int character);
char* my_strrchr(const char* str, int character);
char* my_strstr(const char* str1, const char* str2);
int my_strspn(const char* str1, const char* str2);
int my_strcspn(const char* str1, const char* str2);

// 문자열 길이 계산 함수
int my_strlen(const char* str);

#endif
