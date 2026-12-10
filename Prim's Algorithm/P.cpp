#include <stdio.h>

#define N 6
#define INF 9999

int graph[N][N] = {
    {0, 2, 0, 4, 0, 0},
    {2, 0, 4, 4, 3, 1},
    {0, 4, 0, 0, 0, 5},
    {4, 4, 0, 0, 2, 0},
    {0, 3, 0, 2, 0, 5},
    {0, 1, 5, 0, 5, 0}
};

void prim(int start)
{
    int selected[N] = {0};
    int i, j, k;
    int min, u, v;
    int total = 0;

    selected[start] = 1;

    printf("Prim Algorithm\n");

    for (k = 0; k < N - 1; k++)
    {
        min = INF;
        u = -1;
        v = -1;

        for (i = 0; i < N; i++)
        {
            if (selected[i])
            {
                for (j = 0; j < N; j++)
                {
                    if (!selected[j] && graph[i][j] != 0)
                    {
                        if (graph[i][j] < min)
                        {
                            min = graph[i][j];
                            u = i;
                            v = j;
                        }
                    }
                }
            }
        }

        if (v == -1)
            return;

        selected[v] = 1;
        total += min;

        printf("%c - %c : %d\n",
               'a' + u, 'a' + v, min);
    }

    printf("Total cost : %d\n", total);
}

int main()
{
    prim(0);

    return 0;
}
