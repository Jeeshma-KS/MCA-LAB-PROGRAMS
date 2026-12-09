#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data, color;
    struct node *left, *right, *parent;
};

struct node *root = NULL;

struct node* create(int data)
{
    struct node *newnode;

    newnode = malloc(s#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data, color;
    struct node *left, *right, *parent;
};

struct node *root = NULL;

void leftrotate(struct node *x)
{
    struct node *y = x->right;

    x->right = y->left;

    if(y->left != NULL)
        y->left->parent = x;

    y->parent = x->parent;

    if(x->parent == NULL)
        root = y;
    else if(x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

void rightrotate(struct node *y)
{
    struct node *x = y->left;

    y->left = x->right;

    if(x->right != NULL)
        x->right->parent = y;

    x->parent = y->parent;

    if(y->parent == NULL)
        root = x;
    else if(y == y->parent->right)
        y->parent->right = x;
    else
        y->parent->left = x;

    x->right = y;
    y->parent = x;
}

void fix(struct node *z)
{
    struct node *y;

    while(z != root && z->parent->color == 1)
    {
        if(z->parent == z->parent->parent->left)
        {
            y = z->parent->parent->right;

            if(y != NULL && y->color == 1)
            {
                z->parent->color = 0;
                y->color = 0;
                z->parent->parent->color = 1;
                z = z->parent->parent;
            }
            else
            {
                if(z == z->parent->right)
                {
                    z = z->parent;
                    leftrotate(z);
                }

                z->parent->color = 0;
                z->parent->parent->color = 1;
                rightrotate(z->parent->parent);
            }
        }
        else
        {
            y = z->parent->parent->left;

            if(y != NULL && y->color == 1)
            {
                z->parent->color = 0;
                y->color = 0;
                z->parent->parent->color = 1;
                z = z->parent->parent;
            }
            else
            {
                if(z == z->parent->left)
                {
                    z = z->parent;
                    rightrotate(z);
                }

                z->parent->color = 0;
                z->parent->parent->color = 1;
                leftrotate(z->parent->parent);
            }
        }
    }

    root->color = 0;
}

void insert(int data)
{
    struct node *z, *y = NULL, *x = root;

    z = malloc(sizeof(struct node));

    z->data = data;
    z->color = 1;
    z->left = NULL;
    z->right = NULL;
    z->parent = NULL;

    while(x != NULL)
    {
        y = x;

        if(data < x->data)
            x = x->left;
        else
            x = x->right;
    }

    z->parent = y;

    if(y == NULL)
        root = z;
    else if(data < y->data)
        y->left = z;
    else
        y->right = z;

    fix(z);
}

void inorder(struct node *r)
{
    if(r != NULL)
    {
        inorder(r->left);

        printf("%d(%c) ", r->data,
               r->color == 0 ? 'B' : 'R');

        inorder(r->right);
    }
}

int main()
{
    int n, i, x;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter elements: ");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &x);
        insert(x);
    }

    printf("Inorder traversal: ");
    inorder(root);

    return 0;
}izeof(struct node));

    newnode->data = data;
    newnode->color = 1;
    newnode->left = NULL;
    newnode->right = NULL;
    newnode->parent = NULL;

    return newnode;
}

void inorder(struct node *root)
{
    if(root != NULL)
    {
        inorder(root->left);

        if(root->color == 0)
            printf("%d(B) ", root->data);
        else
            printf("%d(R) ", root->data);

        inorder(root->right);
    }
}

int main()
{
    root = create(20);
    root->color = 0;

    root->left = create(10);
    root->left->parent = root;

    root->right = create(30);
    root->right->parent = root;

    printf("Inorder Traversal:\n");
    inorder(root);

    return 0;
}