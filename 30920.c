#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 단어 정보를 담을 구조체
typedef struct {
    char str[11]; // 단어 (최대 10글자 + NULL)
    int len;      // 길이
    int count;    // 빈도수
} Word;

// 입력받은 생 날것의 단어들을 저장할 배열 (최대 100,000개)
char raw_words[100005][11];

// 빈도수 계산이 끝난 "유니크한 단어"들을 저장할 배열
Word final_words[100005];

// 1차 정렬용 (빈도수를 세기 위해 단순히 알파벳순 정렬)
int compare_raw(const void* a, const void* b) {
    return strcmp((char*)a, (char*)b);
}

// 2차 정렬용 (문제의 조건: 빈도수 -> 길이 -> 사전순)
int compare_final(const void* a, const void* b) {
    Word* w1 = (Word*)a;
    Word* w2 = (Word*)b;

    // 1. 자주 나오는 순 (내림차순)
    if (w1->count != w2->count)
        return w2->count - w1->count;
    
    // 2. 단어 길이가 긴 순 (내림차순)
    if (w1->len != w2->len)
        return w2->len - w1->len;
        
    // 3. 사전 순 (오름차순)
    return strcmp(w1->str, w2->str);
}

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;

    int valid_count = 0;
    for (int i = 0; i < N; i++) {
        char temp[11];
        scanf("%s", temp);
        int len = strlen(temp);
        
        // 길이가 M 이상인 것만 저장
        if (len >= M) {
            strcpy(raw_words[valid_count], temp);
            valid_count++;
        }
    }

    // [단계 1] 같은 단어끼리 뭉치게 하기 위해 일단 알파벳순 정렬
    qsort(raw_words, valid_count, sizeof(raw_words[0]), compare_raw);

    // [단계 2] 뭉쳐있는 단어들을 보며 빈도수 세기 (압축 과정)
    int unique_idx = 0;
    if (valid_count > 0) {
        // 첫 번째 단어 넣기
        strcpy(final_words[0].str, raw_words[0]);
        final_words[0].len = strlen(raw_words[0]);
        final_words[0].count = 1;
        
        for (int i = 1; i < valid_count; i++) {
            // 방금 넣은 단어와 지금 단어가 같으면 카운트만 증가
            if (strcmp(raw_words[i], final_words[unique_idx].str) == 0) {
                final_words[unique_idx].count++;
            } else {
                // 새로운 단어면 다음 칸에 등록
                unique_idx++;
                strcpy(final_words[unique_idx].str, raw_words[i]);
                final_words[unique_idx].len = strlen(raw_words[i]);
                final_words[unique_idx].count = 1;
            }
        }
        unique_idx++; // 마지막 인덱스 + 1이 전체 개수
    }

    // [단계 3] 문제 조건대로 최종 정렬
    qsort(final_words, unique_idx, sizeof(Word), compare_final);

    // 출력
    for (int i = 0; i < unique_idx; i++) {
        printf("%s\n", final_words[i].str);
    }

    return 0;
}

// AI가 풀어준 c버전 코드.