
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *left, *right;
    int lthread, rthread;
};

struct Node* createNode(int value)
{
    struct Node* node =
        (struct Node*)malloc(sizeof(struct Node));

    node->data = value;
    node->left = NULL;
    node->right = NULL;
    node->lthread = 1;
    node->rthread = 1;

    return node;
}

struct Node* insert(struct Node* root, int value)
{
    struct Node *ptr = root, *parent = NULL;

    while (ptr != NULL)
    {
        if (value == ptr->data)
        {
            printf("Duplicate value not allowed\n");
            return root;
        }

        parent = ptr;

        if (value < ptr->data)
        {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else
                break;
        }
        else
        {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else
                break;
        }
    }

    struct Node* temp = createNode(value);

    if (parent == NULL)
        root = temp;
    else if (value < parent->data)
    {
        temp->left = parent->left;
        temp->right = parent;
        parent->lthread = 0;
        parent->left = temp;
    }
    else
    {
        temp->left = parent;
        temp->right = parent->right;
        parent->rthread = 0;
        parent->right = temp;
    }

    return root;
}

void inorder(struct Node* root)
{
    struct Node* ptr = root;

    if (ptr == NULL)
        return;

    while (ptr->lthread == 0)
        ptr = ptr->left;

    while (ptr != NULL)
    {
        printf("%d ", ptr->data);

        if (ptr->rthread == 1)
            ptr = ptr->right;
        else
        {
            ptr = ptr->right;

            while (ptr != NULL && ptr->lthread == 0)
                ptr = ptr->left;
        }
    }
}

int main()
{
    struct Node* root = NULL;

    root = insert(root, 40);
    root = insert(root, 20);
    root = insert(root, 60);
    root = insert(root, 10);
    root = insert(root, 30);
    root = insert(root, 50);
    root = insert(root, 70);

    printf("Double Threaded Binary Tree Inorder: ");
    inorder(root);

    return 0;
}
