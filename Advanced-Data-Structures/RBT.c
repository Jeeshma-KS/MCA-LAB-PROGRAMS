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

    newnode = malloc(sizeof(struct node));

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