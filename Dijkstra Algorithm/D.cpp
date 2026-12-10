#include <stdio.h>

#define TRUE 1
#define FALSE 0
#define INF 10000
#define N 6

int weight[N][N] = {
    {0,   2,   INF, 4,   INF, INF},
    {2,   0,   4,   4,   3,   1},
    {INF, 4,   0,   INF, INF, 5},
    {4,   4,   INF, 0,   2,   INF},
    {INF, 3,   INF, 2,   0,   5},
    {INF, 1,   5,   INF, 5,   0}
};

int distance[N];
int S[N];

void Dijkstra_shortestPath(int v)
{
    int i, j, u, w, min;

    for (i = 0; i < N; i++)
    {
        distance[i] = weight[v][i];
        S[i] = FALSE;
    }

    distance[v] = 0;
    S[v] = TRUE;

    for (i = 0; i < N - 1; i++)
    {
        min = INF;
        u = -1;

        for (j = 0; j < N; j++)
        {
            if (!S[j] && distance[j] < min)
            {
                min = distance[j];
                u = j;
            }
        }

        if (u == -1)
            break;

        S[u] = TRUE;

        for (w = 0; w < N; w++)
        {
            if (!S[w])
            {
                if (distance[u] + weight[u][w]
                    < distance[w])
                {
                    distance[w] =
                        distance[u] + weight[u][w];
                }
            }
        }
    }

    printf("Dijkstra Shortest Path\n");

    for (i = 0; i < N; i++)
    {
        printf("%c -> %c : %d\n",
               'a' + v, 'a' + i, distance[i]);
    }
}

int main()
{
    Dijkstra_shortestPath(0);

    return 0;
}
