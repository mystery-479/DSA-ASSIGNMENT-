#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *newNode(int x) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (!p) { printf("Memory allocation failed.\n"); exit(1); }
    p->data = x; p->next = NULL; return p;
}
void display(Node *head) {
    if (!head) { printf("List is empty.\n"); return; }
    while (head) { printf("%d -> ", head->data); head = head->next; }
    printf("NULL\n");
}
void insertFront(Node **head, int x) {
    Node *p = newNode(x); p->next = *head; *head = p;
}
void insertEnd(Node **head, int x) {
    Node *p = newNode(x), *t;
    if (!*head) { *head = p; return; }
    for (t = *head; t->next; t = t->next) {}
    t->next = p;
}
void insertAfter(Node *head, int key, int x) {
    while (head && head->data != key) head = head->next;
    if (!head) { printf("Key not found.\n"); return; }
    Node *p = newNode(x); p->next = head->next; head->next = p;
}
void deleteKey(Node **head, int key) {
    Node *t = *head, *prev = NULL;
    while (t && t->data != key) { prev = t; t = t->next; }
    if (!t) { printf("Key not found.\n"); return; }
    if (!prev) *head = t->next; else prev->next = t->next;
    free(t);
}
int search(Node *head, int key) {
    while (head) { if (head->data == key) return 1; head = head->next; }
    return 0;
}
int length(Node *head) {
    int n = 0; while (head) { n++; head = head->next; } return n;
}
void invert(Node **head) {
    Node *lead = *head, *middle = NULL, *trail;
    while (lead) {
        trail = middle; middle = lead; lead = lead->next; middle->next = trail;
    }
    *head = middle;
}
void concatenate(Node **a, Node *b) {
    Node *t;
    if (!*a) { *a = b; return; }
    for (t = *a; t->next; t = t->next) {}
    t->next = b;
}
void freeList(Node *head) {
    Node *t; while (head) { t = head; head = head->next; free(t); }
}

typedef struct SNode { char ch; struct SNode *next; } SNode;
typedef struct QNode { char ch; struct QNode *next; } QNode;
int palindrome(const char *word) {
    SNode *top = NULL, *s;
    QNode *front = NULL, *rear = NULL, *q;
    int ok = 1;
    for (int i = 0; word[i]; i++) {
        s = (SNode *)malloc(sizeof(SNode)); s->ch = word[i]; s->next = top; top = s;
        q = (QNode *)malloc(sizeof(QNode)); q->ch = word[i]; q->next = NULL;
        if (!rear) front = rear = q; else { rear->next = q; rear = q; }
    }
    while (top && front) {
        s = top; q = front;
        if (s->ch != q->ch) ok = 0;
        top = top->next; front = front->next; free(s); free(q);
    }
    return ok;
}
int main(void) {
    Node *head = NULL, *second = NULL;
    int choice, x, key;
    char word[100];
    do {
        printf("\n1.Insert front 2.Insert end 3.Insert after key 4.Delete key\n");
        printf("5.Search 6.Display 7.Length 8.Invert 9.Concatenate second chain\n");
        printf("10.Build second chain 11.Palindrome check 12.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: printf("Value: "); scanf("%d", &x); insertFront(&head, x); break;
            case 2: printf("Value: "); scanf("%d", &x); insertEnd(&head, x); break;
            case 3: printf("Key and new value: "); scanf("%d%d", &key, &x); insertAfter(head, key, x); break;
            case 4: printf("Key: "); scanf("%d", &key); deleteKey(&head, key); break;
            case 5: printf("Key: "); scanf("%d", &key); printf("%s\n", search(head, key) ? "Found" : "Not found"); break;
            case 6: display(head); break;
            case 7: printf("Length: %d\n", length(head)); break;
            case 8: invert(&head); printf("List inverted.\n"); break;
            case 9: concatenate(&head, second); second = NULL; printf("Chains concatenated.\n"); break;
            case 10:
                freeList(second); second = NULL;
                printf("Enter values for second chain (-1 to stop): ");
                while (scanf("%d", &x) == 1 && x != -1) insertEnd(&second, x);
                break;
            case 11:
                printf("Enter word: "); scanf("%99s", word);
                printf("%s\n", palindrome(word) ? "Palindrome" : "Not a palindrome"); break;
            case 12: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 12);
    freeList(head); freeList(second);
    return 0;
}
