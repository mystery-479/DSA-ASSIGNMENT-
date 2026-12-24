#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *llink, *rlink;
} Node;

Node *getNode(int value) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (!p) { printf("Memory allocation failed.\n"); exit(1); }
    p->data = value; p->llink = p->rlink = NULL;
    return p;
}
void dinsert(Node *node, Node *newnode) {
    newnode->rlink = node->rlink;
    newnode->llink = node;
    node->rlink->llink = newnode;
    node->rlink = newnode;
}
int ddelete(Node *head, Node *deleted) {
    if (!deleted || deleted == head) {
        printf("Cannot delete the head node.\n"); return 0;
    }
    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;
    free(deleted);
    return 1;
}
void displayForward(Node *head) {
    Node *p = head->rlink;
    printf("Forward: ");
    if (p == head) printf("EMPTY");
    while (p != head) { printf("%d ", p->data); p = p->rlink; }
    printf("\n");
}
void displayBackward(Node *head) {
    Node *p = head->llink;
    printf("Backward: ");
    if (p == head) printf("EMPTY");
    while (p != head) { printf("%d ", p->data); p = p->llink; }
    printf("\n");
}
int verify(Node *head) {
    Node *p = head;
    do {
        if (p != p->llink->rlink || p != p->rlink->llink) return 0;
        p = p->rlink;
    } while (p != head);
    return 1;
}
Node *find(Node *head, int value) {
    Node *p = head->rlink;
    while (p != head) { if (p->data == value) return p; p = p->rlink; }
    return NULL;
}
int main(void) {
    Node *head = getNode(0), *p;
    int choice, x, after;
    head->llink = head->rlink = head;
    do {
        printf("\n1.Insert at end 2.Insert after value 3.Delete value\n");
        printf("4.Display forward/backward 5.Verify 6.Delete all 7.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Value: "); scanf("%d", &x);
                dinsert(head->llink, getNode(x)); break;
            case 2:
                printf("Insert after which value? "); scanf("%d", &after);
                p = find(head, after);
                if (!p) printf("Value not found.\n");
                else { printf("New value: "); scanf("%d", &x); dinsert(p, getNode(x)); }
                break;
            case 3:
                printf("Value to delete: "); scanf("%d", &x);
                p = find(head, x);
                if (!p) printf("Value not found.\n"); else ddelete(head, p);
                break;
            case 4: displayForward(head); displayBackward(head); break;
            case 5: printf("%s\n", verify(head) ? "List links are valid." : "Link error detected."); break;
            case 6:
                while (head->rlink != head) ddelete(head, head->rlink);
                printf("All data nodes deleted.\n"); break;
            case 7: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 7);
    while (head->rlink != head) ddelete(head, head->rlink);
    free(head);
    return 0;
}
