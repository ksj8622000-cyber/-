#include <stdio.h>

#define V 6
#define E 9

typedef struct {
    int start;
    int end;
    int weight;
} Edge;

int parent[V];

int find(int x) {
    if (parent[x] == x)
        return x;

    return parent[x] = find(parent[x]);
}

void Union(int a, int b) {
    a = find(a);
    b = find(b);

    parent[b] = a;
}

void kruskal(Edge edge[]) {
    int i, j;
    int count = 0;
    int total = 0;
    Edge temp;

    // 부모 정점 초기화
    for (i = 0; i < V; i++)
        parent[i] = i;

    // 가중치 기준 오름차순 정렬
    for (i = 0; i < E - 1; i++) {
        for (j = 0; j < E - i - 1; j++) {
            if (edge[j].weight > edge[j + 1].weight) {
                temp = edge[j];
                edge[j] = edge[j + 1];
                edge[j + 1] = temp;
            }
        }
    }

    printf("크루스칼 알고리즘 II\n\n");

    // 가중치가 낮은 간선부터 삽입
    for (i = 0; i < E; i++) {
        int a = edge[i].start;
        int b = edge[i].end;

        // 사이클이 발생하지 않는 경우
        if (find(a) != find(b)) {
            Union(a, b);

            printf("(%c, %c) : %d\n",
                   a + 'a', b + 'a', edge[i].weight);

            total += edge[i].weight;
            count++;
        }

        // 간선이 n-1개가 되면 종료
        if (count == V - 1)
            break;
    }

    printf("\n최소 비용 : %d\n", total);
}

int main(void) {
    Edge edge[E] = {
        {0, 1, 2},  // a-b
        {0, 3, 4},  // a-d
        {1, 3, 4},  // b-d
        {1, 2, 4},  // b-c
        {1, 4, 3},  // b-e
        {1, 5, 1},  // b-f
        {2, 5, 5},  // c-f
        {3, 4, 2},  // d-e
        {4, 5, 5}   // e-f
    };

    kruskal(edge);

    return 0;
}
