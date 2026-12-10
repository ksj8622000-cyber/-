
#include <stdio.h>
#include <stdlib.h>

// 힙 재구성
void makeHeap(int a[], int h, int m)
{
    int j;
    int temp = a[h];

    for (j = 2 * h; j <= m; j = 2 * j)
    {
        if (j < m)
        {
            if (a[j] < a[j + 1])
                j = j + 1;
        }

        if (temp >= a[j])
            break;
        else
            a[j / 2] = a[j];
    }

    a[j / 2] = temp;
}

// 힙 정렬
void heapSort(int a[], int n)
{
    int i, temp;

    // 배열을 최대 힙으로 변환
    for (i = n / 2; i >= 1; i--)
    {
        makeHeap(a, i, n);
    }

    // 루트 노드를 배열의 마지막 자리에 저장
    for (i = n - 1; i >= 1; i--)
    {
        temp = a[1];
        a[1] = a[i + 1];
        a[i + 1] = temp;

        // 최대 힙 재구성
        makeHeap(a, 1, i);
    }
}

// 메인 함수
int main(void)
{
    int a[] = {0, 69, 10, 30, 2, 16, 8, 31, 22};
    int n = sizeof(a) / sizeof(a[0]) - 1;
    int i;

    printf("정렬 전 : ");

    for (i = 1; i <= n; i++)
    {
        printf("%d ", a[i]);
    }

    heapSort(a, n);

    printf("\n정렬 후 : ");

    for (i = 1; i <= n; i++)
    {
        printf("%d ", a[i]);
    }

    printf("\n\n");

    system("pause");

    return 0;
}

