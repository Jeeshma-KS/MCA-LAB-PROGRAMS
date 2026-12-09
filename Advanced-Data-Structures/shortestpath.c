#include <stdio.h>
#include <stdlib.h>

#define INF 9999

struct Node
{
    int vertex, key, degree;
    struct Node *parent, *child, *sibling;
};

struct Node *newNode(int v, int k)
{
    struct Node *n = malloc(sizeof(struct Node));

    n->vertex = v;
    n->key = k;
    n->degree = 0;
    n->parent = n->child = n->sibling = NULL;

    return n;
}

// Merge two binomial heaps
struct Node *merge(struct Node *h1, struct Node *h2)
{
    struct Node *head = NULL, **tail = &head;

    while (h1 && h2)
    {
        if (h1->degree <= h2->degree)
        {
            *tail = h1;
            h1 = h1->sibling;
        }
        else
        {
            *tail = h2;
            h2 = h2->sibling;
        }

        tail = &((*tail)->sibling);
    }

    *tail = h1 ? h1 : h2;
    return head;
}

void link(struct Node *y, struct Node *z)
{
    y->parent = z;
    y->sibling = z->child;
    z->child = y;
    z->degree++;
}

// Union operation
struct Node *unionHeap(struct Node *h1, struct Node *h2)
{
    struct Node *head = merge(h1, h2);

    if (!head)
        return NULL;

    struct Node *prev = NULL;
    struct Node *curr = head;
    struct Node *next = curr->sibling;

    while (next)
    {
        if (curr->degree != next->degree ||
            (next->sibling &&
             next->sibling->degree == curr->degree))
        {
            prev = curr;
            curr = next;
        }
        else if (curr->key <= next->key)
        {
            curr->sibling = next->sibling;
            link(next, curr);
        }
        else
        {
            if (!prev)
                head = next;
            else
                prev->sibling = next;

            link(curr, next);
            curr = next;
        }

        next = curr->sibling;
    }

    return head;
}

// Insert operation
struct Node *insert(struct Node *heap, int v, int k)
{
    return unionHeap(heap, newNode(v, k));
}

// Extract minimum operation
struct Node *extractMin(struct Node **heap)
{
    struct Node *min = *heap;
    struct Node *prevMin = NULL;
    struct Node *prev = NULL;
    struct Node *curr = *heap;

    while (curr)
    {
        if (curr->key < min->key)
        {
            min = curr;
            prevMin = prev;
        }

        prev = curr;
        curr = curr->sibling;
    }

    if (prevMin)
        prevMin->sibling = min->sibling;
    else
        *heap = min->sibling;

    struct Node *child = min->child;
    struct Node *rev = NULL;

    while (child)
    {
        struct Node *next = child->sibling;
        child->parent = NULL;
        child->sibling = rev;
        rev = child;
        child = next;
    }

    *heap = unionHeap(*heap, rev);

    return min;
}

// Decrease key
void decreaseKey(struct Node *heap, int v, int newKey)
{
    struct Node *p = heap;

    if (!p)
        return;

    if (p->vertex == v && newKey < p->key)
        p->key = newKey;

    decreaseKey(p->child, v, newKey);
    decreaseKey(p->sibling, v, newKey);
}

// Main function
int main()
{
    int n, source, i, j;
    int cost[10][10], dist[10], visited[10];

    struct Node *heap = NULL;
    struct Node *temp;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    printf("Enter cost adjacency matrix:\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            scanf("%d", &cost[i][j]);

            if (cost[i][j] == 0 && i != j)
                cost[i][j] = INF;
        }
    }

    printf("Enter source vertex: ");
    scanf("%d", &source);

    for (i = 0; i < n; i++)
    {
        dist[i] = INF;
        visited[i] = 0;
    }

    dist[source] = 0;

    // Insert all vertices into heap
    for (i = 0; i < n; i++)
        heap = insert(heap, i, dist[i]);

    while (heap)
    {
        temp = extractMin(&heap);

        int u = temp->vertex;
        free(temp);

        if (dist[u] == INF)
            break;

        if (visited[u])
            continue;

        visited[u] = 1;

        for (j = 0; j < n; j++)
        {
            if (!visited[j] && cost[u][j] != INF &&
                dist[u] + cost[u][j] < dist[j])
            {
                dist[j] = dist[u] + cost[u][j];

                // Insert updated distance
                heap = insert(heap, j, dist[j]);
            }
        }
    }

    printf("\nMinimum cost from source %d:\n", source);

    for (i = 0; i < n; i++)
    {
        if (dist[i] == INF)
            printf("Vertex %d : Unreachable\n", i);
        else
            printf("Vertex %d : %d\n", i, dist[i]);
    }

    return 0;
}


