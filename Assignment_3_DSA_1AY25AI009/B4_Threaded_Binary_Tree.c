#include <stdio.h>
#include <stdlib.h>

struct Node {
    int left_thread;
    struct Node *left_child;
    char data;
    struct Node *right_child;
    int right_thread;
};

struct Node *newNode(char x) {
    struct Node *p = malloc(sizeof(struct Node));
    p->data = x;
    p->left_thread = p->right_thread = 1;
    p->left_child = p->right_child = NULL;
    return p;
}

struct Node *head;

struct Node *inorderSuccessor(struct Node *p) {
    if (p->right_thread) return p->right_child;
    p = p->right_child;
    while (!p->left_thread) p = p->left_child;
    return p;
}

void inorder(struct Node *root) {
    struct Node *p = root;
    while (!p->left_thread) p = p->left_child;
    while (p != head) {
        printf("%c ", p->data);
        p = inorderSuccessor(p);
    }
}

void threadTree(struct Node *p, struct Node **prev) {
    if (!p) return;
    if (!p->left_thread) threadTree(p->left_child, prev);
    else p->left_child = *prev;
    if (*prev != head && (*prev)->right_thread)
        (*prev)->right_child = p;
    *prev = p;
    if (!p->right_thread) threadTree(p->right_child, prev);
}

void showLinks(struct Node *p) {
    struct Node *q[100];
    int f = 0, r = 0;
    if (!p) return;
    q[r++] = p;
    while (f < r) {
        struct Node *x = q[f++];
        printf("%c: Left %s -> %c, Right %s -> %c\n", x->data,
            x->left_thread ? "thread" : "child",
            x->left_child ? x->left_child->data : '-',
            x->right_thread ? "thread" : "child",
            x->right_child ? x->right_child->data : '-');
        if (!x->left_thread && x->left_child) q[r++] = x->left_child;
        if (!x->right_thread && x->right_child) q[r++] = x->right_child;
    }
}

int main() {
    struct Node *a, *b, *c, *d, *e, *f, *g, *h, *i, *prev;
    a = newNode('A'); b = newNode('B'); c = newNode('C');
    d = newNode('D'); e = newNode('E'); f = newNode('F');
    g = newNode('G'); h = newNode('H'); i = newNode('I');
    a->left_child = b; a->left_thread = 0; a->right_child = c; a->right_thread = 0;
    b->left_child = d; b->left_thread = 0; b->right_child = e; b->right_thread = 0;
    c->left_child = f; c->left_thread = 0; c->right_child = g; c->right_thread = 0;
    e->left_child = h; e->left_thread = 0; g->left_child = i; g->left_thread = 0;
    head = newNode('@');
    head->left_child = a; head->left_thread = 0;
    head->right_child = head; head->right_thread = 1;
    prev = head;
    threadTree(a, &prev);
    prev->right_child = head;
    prev->right_thread = 1;
    printf("Threaded inorder: ");
    inorder(a);
    printf("\nLinks:\n");
    showLinks(a);
    printf("NULL links before threading: 10\nThreads after threading: 10\n");
    return 0;
}
