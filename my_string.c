#include <stdio.h>
#include "my_string.h"

// 문자열의 끝('\0')을 만날 때까지 글자 수를 세어 길이 반환
int my_strlen(const char* str) {
    int count = 0;
    while (str[count] != '\0') {
        count++;
    }
    return count;
}

// 두 문자열을 앞에서부터 비교하여 같으면 0, 다르면 아스키 코드 차이 반환
int my_strcmp(const char* str1, const char* str2) {
    int i = 0;
    while (str1[i] != '\0' && str2[i] != '\0') {
        if (str1[i] != str2[i]) {
            return str1[i] - str2[i]; // 다른 문자가 나오면 즉시 차이값 반환
        }
        i++;
    }
    return str1[i] - str2[i]; // 한쪽이 먼저 끝난 경우 '\0'과의 차이 반환
}

// source에서 최대 num개 문자를 destination에 복사
char* my_strncpy(char* destination, const char* source, int num) {
    int i = 0;
    // 1단계: num개 미만이고 원본이 끝나지 않았을 동안 복사
    while (i < num && source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }
    // 2단계: 원본 길이가 num보다 짧으면 남은 칸은 '\0'으로 채움
    while (i < num) {
        destination[i] = '\0';
        i++;
    }
    return destination;
}

// destination 문자열 뒤에 source의 앞부분 num개 문자를 이어 붙임
char* my_strncat(char* destination, const char* source, int num) {
    int dest_len = my_strlen(destination); // 기존 문자열의 끝('\0') 위치 찾기
    int i = 0;
    while (i < num && source[i] != '\0') {
        destination[dest_len + i] = source[i];
        i++;
    }
    destination[dest_len + i] = '\0'; // 이어 붙인 뒤 마지막에 '\0' 마무리
    return destination;
}

// 두 문자열의 앞에서부터 최대 num개까지만 비교
int my_strncmp(const char* str1, const char* str2, int num) {
    int i = 0;
    while (i < num) {
        // 문자가 다르거나 둘 중 하나가 끝나면 차이 반환
        if (str1[i] != str2[i] || str1[i] == '\0' || str2[i] == '\0') {
            return str1[i] - str2[i];
        }
        i++;
    }
    return 0; // num개까지 모두 일치하면 0 반환
}

// 앞에서부터 character와 처음 일치하는 문자의 주소 반환
char* my_strchr(const char* str, int character) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == (char)character) {
            return (char*)&str[i]; // 찾자마자 해당 위치 주소 반환
        }
        i++;
    }
    // 찾는 문자가 '\0'인 경우 문자열 끝 주소 반환
    if ((char)character == '\0') {
        return (char*)&str[i];
    }
    return NULL; // 못 찾으면 NULL 반환
}

// 뒤에서부터(마지막으로) character와 일치하는 문자의 주소 반환
char* my_strrchr(const char* str, int character) {
    char* last_found = NULL; // 마지막으로 찾은 주소를 계속 덮어쓸 변수
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == (char)character) {
            last_found = (char*)&str[i]; // 멈추지 않고 끝까지 가면서 주소 갱신
        }
        i++;
    }
    if ((char)character == '\0') {
        return (char*)&str[i];
    }
    return last_found;
}

// str1 내부에서 부분 문자열 str2가 시작되는 첫 번째 주소 반환
char* my_strstr(const char* str1, const char* str2) {
    if (str2[0] == '\0') {
        return (char*)str1; // 찾는 문자열이 비어있으면 str1 시작 주소 반환
    }
    for (int i = 0; str1[i] != '\0'; i++) {
        int j = 0;
        // i번째 위치에서부터 str2와 몇 글자 연속으로 같은지 검사
        while (str1[i + j] != '\0' && str2[j] != '\0' && str1[i + j] == str2[j]) {
            j++;
        }
        if (str2[j] == '\0') {
            return (char*)&str1[i]; // str2 끝까지 다 일치하면 시작점 주소 반환
        }
    }
    return NULL;
}

// str1 앞에서부터 str2에 포함된 문자들로만 연속된 길이 계산
int my_strspn(const char* str1, const char* str2) {
    int count = 0;
    for (int i = 0; str1[i] != '\0'; i++) {
        int found = 0;
        for (int j = 0; str2[j] != '\0'; j++) {
            if (str1[i] == str2[j]) {
                found = 1;
                break;
            }
        }
        if (found == 1) {
            count++;
        } else {
            break; // str2에 없는 문자가 나오면 즉시 중단
        }
    }
    return count;
}

// str1에서 str2에 포함된 문자가 처음 나오기 전까지의 길이 계산
int my_strcspn(const char* str1, const char* str2) {
    int count = 0;
    for (int i = 0; str1[i] != '\0'; i++) {
        for (int j = 0; str2[j] != '\0'; j++) {
            if (str1[i] == str2[j]) {
                return count; // 일치하는 문자를 만나는 순간 지금까지 센 길이 반환
            }
        }
        count++;
    }
    return count;
}
