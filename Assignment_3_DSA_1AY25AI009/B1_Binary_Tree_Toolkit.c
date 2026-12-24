#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char data;
    struct Node *left, *right;
};

struct Node *newNode(char x) {
    struct Node *p = malloc(sizeof(struct Node));
    p->data = x;
    p->left = p->right = NULL;
    return p;
}

struct Node *build(char s[]) {
    struct Node *q[1000], *root;
    int front = 0, rear = 0, i = 0;
    if (s[0] == '#' || s[0] == '\0') return NULL;
    root = newNode(s[i++]);
    q[rear++] = root;
    while (front < rear && s[i]) {
        struct Node *p = q[front++];
        if (s[i] != '#') {
            p->left = newNode(s[i]);
            q[rear++] = p->left;
        }
        i++;
        if (!s[i]) break;
        if (s[i] != '#') {
            p->right = newNode(s[i]);
            q[rear++] = p->right;
        }
        i++;
    }
    return root;
}

void preorder(struct Node *p) {
    if (p) {
        printf("%c ", p->data);
        preorder(p->left);
        preorder(p->right);
    }
}

void inorder(struct Node *p) {
    if (p) {
        inorder(p->left);
        printf("%c ", p->data);
        inorder(p->right);
    }
}

void postorder(struct Node *p) {
    if (p) {
        postorder(p->left);
        postorder(p->right);
        printf("%c ", p->data);
    }
}

void iterativeInorder(struct Node *root) {
    struct Node *st[1000], *p = root;
    int top = -1;
    while (p || top != -1) {
        while (p) {
            st[++top] = p;
            p = p->left;
        }
        p = st[top--];
        printf("%c ", p->data);
        p = p->right;
    }
}

void levelOrder(struct Node *root) {
    struct Node *q[1000];
    int f = 0, r = 0;
    if (!root) return;
    q[r++] = root;
    while (f < r) {
        struct Node *p = q[f++];
        printf("%c ", p->data);
        if (p->left) q[r++] = p->left;
        if (p->right) q[r++] = p->right;
    }
}

int nodes(struct Node *p) {
    if (!p) return 0;
    return 1 + nodes(p->left) + nodes(p->right);
}

int leaves(struct Node *p) {
    if (!p) return 0;
    if (!p->left && !p->right) return 1;
    return leaves(p->left) + leaves(p->right);
}

int degree2(struct Node *p) {
    if (!p) return 0;
    return (p->left && p->right) + degree2(p->left) + degree2(p->right);
}

int height(struct Node *p) {
    int a, b;
    if (!p) return 0;
    a = height(p->left);
    b = height(p->right);
    return 1 + (a > b ? a : b);
}

int full(struct Node *p) {
    if (!p) return 1;
    if ((!p->left && p->right) || (p->left && !p->right)) return 0;
    return full(p->left) && full(p->right);
}

int main() {
    char s[1000];
    struct Node *root;
    int n, l, d, h;
    printf("Enter level order string (# for no child): ");
    scanf("%999s", s);
    root = build(s);
    printf("Preorder: "); preorder(root);
    printf("\nInorder: "); inorder(root);
    printf("\nPostorder: "); postorder(root);
    printf("\nIterative inorder: "); iterativeInorder(root);
    printf("\nLevel order: "); levelOrder(root);
    n = nodes(root); l = leaves(root); d = degree2(root); h = height(root);
    printf("\nNodes: %d\nLeaves: %d\nDegree 2 nodes: %d\nHeight: %d\n", n, l, d, h);
    printf("n0 = n2 + 1: %s\n", l == d + 1 ? "Yes" : "No");
    printf("Maximum nodes for depth: %d\n", h ? (1 << h) - 1 : 0);
    printf("Full binary tree: %s\n", full(root) ? "Yes" : "No");
    return 0;
}
