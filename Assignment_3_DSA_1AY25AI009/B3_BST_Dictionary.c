#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
};

struct Node *newNode(int x) {
    struct Node *p = malloc(sizeof(struct Node));
    p->data = x;
    p->left = p->right = NULL;
    return p;
}

struct Node *insert(struct Node *root, int x) {
    if (!root) return newNode(x);
    if (x < root->data) root->left = insert(root->left, x);
    else if (x > root->data) root->right = insert(root->right, x);
    else printf("Duplicate key\n");
    return root;
}

struct Node *search(struct Node *root, int x) {
    if (!root || root->data == x) return root;
    if (x < root->data) return search(root->left, x);
    return search(root->right, x);
}

int iterativeSearch(struct Node *root, int x) {
    while (root) {
        if (root->data == x) return 1;
        if (x < root->data) root = root->left;
        else root = root->right;
    }
    return 0;
}

struct Node *minimum(struct Node *p) {
    while (p && p->left) p = p->left;
    return p;
}

struct Node *maximum(struct Node *p) {
    while (p && p->right) p = p->right;
    return p;
}

struct Node *deleteNode(struct Node *root, int x) {
    struct Node *p;
    if (!root) return NULL;
    if (x < root->data) root->left = deleteNode(root->left, x);
    else if (x > root->data) root->right = deleteNode(root->right, x);
    else {
        if (!root->left) {
            p = root->right;
            free(root);
            return p;
        }
        if (!root->right) {
            p = root->left;
            free(root);
            return p;
        }
        p = maximum(root->left);
        root->data = p->data;
        root->left = deleteNode(root->left, p->data);
    }
    return root;
}

void inorder(struct Node *p) {
    if (p) {
        inorder(p->left);
        printf("%d ", p->data);
        inorder(p->right);
    }
}

int count(struct Node *p) {
    if (!p) return 0;
    return 1 + count(p->left) + count(p->right);
}

int height(struct Node *p) {
    int a, b;
    if (!p) return 0;
    a = height(p->left);
    b = height(p->right);
    return 1 + (a > b ? a : b);
}

int main() {
    struct Node *root = NULL, *p;
    int ch, x;
    do {
        printf("\n1.Insert 2.Recursive search 3.Iterative search 4.Delete 5.Inorder 6.Min Max Height Count 0.Exit\n");
        scanf("%d", &ch);
        if (ch == 1) {
            printf("Key: "); scanf("%d", &x);
            root = insert(root, x);
        } else if (ch == 2) {
            printf("Key: "); scanf("%d", &x);
            printf(search(root, x) ? "Found\n" : "Not found\n");
        } else if (ch == 3) {
            printf("Key: "); scanf("%d", &x);
            printf(iterativeSearch(root, x) ? "Found\n" : "Not found\n");
        } else if (ch == 4) {
            printf("Key: "); scanf("%d", &x);
            root = deleteNode(root, x);
        } else if (ch == 5) {
            inorder(root); printf("\n");
        } else if (ch == 6) {
            p = minimum(root);
            printf("Minimum: %d\n", p ? p->data : -1);
            p = maximum(root);
            printf("Maximum: %d\n", p ? p->data : -1);
            printf("Height: %d\nCount: %d\n", height(root), count(root));
        }
    } while (ch != 0);
    return 0;
}
