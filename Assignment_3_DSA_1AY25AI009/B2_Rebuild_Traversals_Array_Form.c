#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char data;
    struct Node *left, *right;
};

int pos;

struct Node *build(char pre[], char in[], int start, int end) {
    int i;
    struct Node *p;
    if (start > end) return NULL;
    p = malloc(sizeof(struct Node));
    p->data = pre[pos++];
    p->left = p->right = NULL;
    for (i = start; i <= end; i++)
        if (in[i] == p->data) break;
    if (i > end) return NULL;
    p->left = build(pre, in, start, i - 1);
    p->right = build(pre, in, i + 1, end);
    return p;
}

void preorder(struct Node *p) {
    if (p) {
        printf("%c", p->data);
        preorder(p->left);
        preorder(p->right);
    }
}

void inorder(struct Node *p) {
    if (p) {
        inorder(p->left);
        printf("%c", p->data);
        inorder(p->right);
    }
}

void postorder(struct Node *p) {
    if (p) {
        postorder(p->left);
        postorder(p->right);
        printf("%c", p->data);
    }
}

void store(struct Node *p, char a[], int i, int *max) {
    if (!p || i >= 32768) return;
    a[i] = p->data;
    if (i > *max) *max = i;
    store(p->left, a, 2 * i, max);
    store(p->right, a, 2 * i + 1, max);
}

int main() {
    char pre[100], in[100];
    char a[32768] = {0};
    struct Node *root;
    int n, i, max = 0, index;
    printf("Enter preorder: ");
    scanf("%99s", pre);
    printf("Enter inorder: ");
    scanf("%99s", in);
    n = strlen(pre);
    if (n != (int)strlen(in)) {
        printf("Inconsistent traversals\n");
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (!strchr(in, pre[i]) || strchr(pre + i + 1, pre[i])) {
            printf("Invalid or inconsistent input\n");
            return 0;
        }
    }
    for (i = 0; i < n; i++)
        if (!strchr(pre, in[i])) {
            printf("Invalid or inconsistent input\n");
            return 0;
        }
    pos = 0;
    root = build(pre, in, 0, n - 1);
    printf("Postorder: "); postorder(root);
    printf("\nGenerated preorder: "); preorder(root);
    printf("\nGenerated inorder: "); inorder(root);
    store(root, a, 1, &max);
    printf("\nArray representation:\n");
    for (i = 1; i <= max; i++)
        printf("%d : %c\n", i, a[i] ? a[i] : '-');
    printf("Enter index to inspect: ");
    scanf("%d", &index);
    if (index > 1 && index / 2 <= max)
        printf("Parent: %c\n", a[index / 2] ? a[index / 2] : '-');
    else printf("Parent: -\n");
    printf("Left child: %c\n", 2 * index <= max && a[2 * index] ? a[2 * index] : '-');
    printf("Right child: %c\n", 2 * index + 1 <= max && a[2 * index + 1] ? a[2 * index + 1] : '-');
    printf("Wasted cells: %d\n", max - n);
    return 0;
}
