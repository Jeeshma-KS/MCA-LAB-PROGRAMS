#include <stdio.h>

int main()
{
    int cost[10][10], visited[10] = {0};
    int n, i, j, ne = 1;
    int min, a, b, u, v, total = 0;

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

    visited[1] = 1;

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
                    if(visited[i] == 1 && visited[j] == 0)
                    {
                        min = cost[i][j];
                        a = u = i;
                        b = v = j;
                    }
                }
            }
        }

        if(min == 999)
        {
            printf("Graph is not connected");
            return 0;
        }

        printf("%d -> %d = %d\n", a, b, min);

        total = total + min;
        visited[b] = 1;
        ne++;
    }

    printf("Minimum cost = %d", total);

    return 0;
}