
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    int npl;
    struct Node *left, *right;
};

struct Node* merge(struct Node *h1, struct Node *h2) {
    struct Node *temp;

    if (h1 == NULL)
        return h2;

    if (h2 == NULL)
        return h1;

    if (h1->data > h2->data) {
        temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = merge(h1->right, h2);

    if (h1->left == NULL ||
        h1->left->npl < h1->right->npl) {
        temp = h1->left;
        h1->left = h1->right;
        h1->right = temp;
    }

    if (h1->right == NULL)
        h1->npl = 0;
    else
        h1->npl = h1->right->npl + 1;

    return h1;
}

struct Node* createNode(int value) {
    struct Node *newNode =
        (struct Node*)malloc(sizeof(struct Node));

    if (newNode == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    newNode->data = value;
    newNode->npl = 0;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

struct Node* insert(struct Node *root, int value) {
    return merge(root, createNode(value));
}

void preorder(struct Node *root) {
    if (root != NULL) {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

struct Node* deleteMin(struct Node *root) {
    if (root == NULL) {
        printf("Heap is empty\n");
        return NULL;
    }

    struct Node *temp = root;

    printf("Deleted minimum element: %d\n", root->data);

    root = merge(root->left, root->right);

    free(temp);

    return root;
}

int main() {
    struct Node *heap1 = NULL;
    struct Node *heap2 = NULL;
    int n, i, value;

    printf("Enter number of elements in Heap 1: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);
        heap1 = insert(heap1, value);
    }

    printf("\nEnter number of elements in Heap 2: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter value: ");
        scanf("%d", &value);
        heap2 = insert(heap2, value);
    }

    printf("\nHeap 1: ");
    preorder(heap1);

    printf("\nHeap 2: ");
    preorder(heap2);

    heap1 = merge(heap1, heap2);
    heap2 = NULL;

    printf("\n\nAfter Merging: ");
    preorder(heap1);

    printf("\n");

    heap1 = deleteMin(heap1);

    printf("\nAfter Deleting Minimum: ");
    preorder(heap1);

    printf("\n");

    return 0;
}
