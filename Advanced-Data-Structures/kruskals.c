#include <stdio.h>

int parent[10];

int find(int x)
{
    while(parent[x] != x)
        x = parent[x];

    return x;
}

void union_set(int a, int b)
{
    int x = find(a);
    int y = find(b);

    parent[y] = x;
}

int main()
{
    int cost[10][10];
    int i, j, n, min;
    int a, b, u, v;
    int total = 0, ne = 1;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter cost adjacency matrix:\n");

    for(i = 1; i <= n; i++)
    {
        for(j = 1; j <= n; j++)
        {
            scanf("%d", &cost[i][j]);

            if(cost[i][j] == 0)
                cost[i][j] = 999;
        }
    }

    for(i = 1; i <= n; i++)
        parent[i] = i;

    printf("Edges in Minimum Spanning Tree:\n");

    while(ne < n)
    {
        min = 999;

        for(i = 1; i <= n; i++)
        {
            for(j = 1; j <= n; j++)
            {
                if(cost[i][j] < min)
                {
                    min = cost[i][j];
                    a = u = i;
                    b = v = j;
                }
            }
        }

        u = find(u);
        v = find(v);

        if(u != v)
        {
            printf("%d -> %d = %d\n", a, b, min);

            total = total + min;
            union_set(u, v);
            ne++;
        }

        cost[a][b] = cost[b][a] = 999;
    }

    printf("Minimum cost = %d", total);

    return 0;
}