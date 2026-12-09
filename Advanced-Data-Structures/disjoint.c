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

    if(x != y)
        parent[y] = x;
}

int main()
{
    int n, i, a, b;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
        parent[i] = i;

    printf("Enter two elements for union: ");
    scanf("%d%d", &a, &b);

    union_set(a, b);

    printf("Enter element to find: ");
    scanf("%d", &a);

    printf("Set representative = %d", find(a));

    return 0;
}