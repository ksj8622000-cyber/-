#include <stdio.h>

#define INDEX_SIZE 3

typedef int element;

// 인덱스 테이블 구조체
typedef struct {
    int index;
    element key;
} iTable;

iTable indexTable[INDEX_SIZE];

// 지정 범위 안에서 순차 검색
void sequentialSearch3(element a[], int begin, int end, element key) {
    int i = begin;

    printf("\n%3d를 검색하라! ->> ", key);

    while (i < end && a[i] < key)
        i++;

    if (i < end && a[i] == key)
        printf("%3d번째에 검색 성공!\n", (i - begin) + 1);
    else
        printf("%3d번째에 검색 실패!\n", (i - begin) + 1);
}

// 인덱스 테이블 만들기
iTable* makeIndexTable(element a[], int size) {
    int i, n;

    n = size / INDEX_SIZE;

    if (size % INDEX_SIZE > 0)
        n++;

    for (i = 0; i < INDEX_SIZE; i++) {
        indexTable[i].index = i * n;
        indexTable[i].key = a[i * n];
    }

    return indexTable;
}

// 인덱스 순차 검색
void indexSearch(iTable indexTable[], element a[], int n, element key) {
    int i, begin, end;

    if (key < a[0] || key > a[n - 1]) {
        printf("\n찾는 키가 없습니다. 검색 실패!\n");
        return;
    }

    // 인덱스 테이블을 검색하여 검색 범위 결정
    for (i = 0; i < INDEX_SIZE - 1; i++) {
        if (indexTable[i].key <= key &&
            indexTable[i + 1].key > key) {

            begin = indexTable[i].index;
            end = indexTable[i + 1].index;
            break;
        }
    }

    if (i == INDEX_SIZE - 1) {
        begin = indexTable[i].index;
        end = n;
    }

    sequentialSearch3(a, begin, end, key);
}

// 메인 함수
int main(void) {
    element a[] = {1, 2, 8, 9, 11, 19, 29};
    int i, size = sizeof(a) / sizeof(a[0]);
    iTable* indexTable;

    printf("\n\t<< 검색 대상 자료 >>\n");

    for (i = 0; i < size; i++)
        printf("%5d", a[i]);

    puts("");

    printf("\n\n\t<< 색인 순차 검색 >>\n");

    indexTable = makeIndexTable(a, size);

    indexSearch(indexTable, a, size, 9);
    indexSearch(indexTable, a, size, 6);

    getchar();
    return 0;
}
