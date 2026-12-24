#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct Entry {
    int row, col, value;
    struct Entry *right, *down;
} Entry;

typedef struct Head {
    Entry *rowFirst;
    Entry *colFirst;
    struct Head *next;
} Head;

int main(void) {
    int rows, cols, terms, i, r, c, v, maxDim, allocated;
    Head *head[MAX + 1];
    Entry *rowTail[MAX], *colTail[MAX];

    printf("Enter rows, columns and number of non-zero terms: ");
    scanf("%d%d%d", &rows, &cols, &terms);
    if (rows < 1 || cols < 1 || rows > MAX || cols > MAX ||
        terms < 0 || terms > rows * cols) {
        printf("Invalid dimensions or term count.\n");
        return 1;
    }

    maxDim = rows > cols ? rows : cols;
    allocated = maxDim + terms + 1;

    for (i = 0; i <= maxDim; i++) {
        head[i] = (Head *)malloc(sizeof(Head));
        if (!head[i]) { printf("Memory allocation failed.\n"); return 1; }
        head[i]->rowFirst = head[i]->colFirst = NULL;
        head[i]->next = NULL;
        if (i > 0) head[i - 1]->next = head[i];
    }
    for (i = 0; i < MAX; i++) rowTail[i] = colTail[i] = NULL;

    printf("Enter triples (row column value), using 0-based indices in row-major order:\n");
    for (i = 0; i < terms; i++) {
        Entry *e;
        scanf("%d%d%d", &r, &c, &v);
        if (r < 0 || r >= rows || c < 0 || c >= cols || v == 0) {
            printf("Invalid triple.\n");
            return 1;
        }
        e = (Entry *)malloc(sizeof(Entry));
        if (!e) { printf("Memory allocation failed.\n"); return 1; }
        e->row = r; e->col = c; e->value = v;
        e->right = e->down = NULL;

        if (!head[r]->rowFirst) head[r]->rowFirst = e;
        else rowTail[r]->right = e;
        rowTail[r] = e;

        if (!head[c]->colFirst) head[c]->colFirst = e;
        else colTail[c]->down = e;
        colTail[c] = e;
    }

    printf("\nMatrix:\n");
    for (r = 0; r < rows; r++) {
        Entry *p = head[r]->rowFirst;
        for (c = 0; c < cols; c++) {
            if (p && p->col == c) {
                printf("%5d", p->value);
                p = p->right;
            } else printf("%5d", 0);
        }
        printf("\n");
    }

    printf("\nNodes allocated: %d\nExpected nodes: %d\n", allocated, maxDim + terms + 1);
    printf("\nColumn sums:\n");
    for (c = 0; c < cols; c++) {
        int sum = 0;
        Entry *p = head[c]->colFirst;
        while (p) { sum += p->value; p = p->down; }
        printf("Column %d = %d\n", c, sum);
    }

    for (r = 0; r < rows; r++) {
        Entry *p = head[r]->rowFirst;
        while (p) {
            Entry *next = p->right;
            free(p);
            p = next;
        }
    }
    for (i = 0; i <= maxDim; i++) free(head[i]);
    return 0;
}
