#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node *next;
};

struct Node *list[50];
int matrix[50][50], n, directed, edges;

void insertEdge(int u, int v) {
    struct Node *p;
    if (u == v || matrix[u][v]) {
        printf("Invalid or duplicate edge\n");
        return;
    }
    matrix[u][v] = 1;
    p = malloc(sizeof(struct Node));
    p->vertex = v; p->next = list[u]; list[u] = p;
    if (!directed) {
        matrix[v][u] = 1;
        p = malloc(sizeof(struct Node));
        p->vertex = u; p->next = list[v]; list[v] = p;
    }
    edges++;
}

void deleteEdge(int u, int v) {
    struct Node **p, *q;
    if (!matrix[u][v]) return;
    matrix[u][v] = 0;
    p = &list[u];
    while (*p && (*p)->vertex != v) p = &(*p)->next;
    if (*p) { q = *p; *p = q->next; free(q); }
    if (!directed) {
        matrix[v][u] = 0;
        p = &list[v];
        while (*p && (*p)->vertex != u) p = &(*p)->next;
        if (*p) { q = *p; *p = q->next; free(q); }
    }
    edges--;
}

int adjacent(int u, int v) {
    return matrix[u][v];
}

int isEmpty() {
    return edges == 0;
}

int main() {
    int e, u, v, i, j, indeg, outdeg, degreeSum = 0;
    printf("Enter vertices and edges: ");
    scanf("%d%d", &n, &e);
    printf("Enter 0 for undirected, 1 for directed: ");
    scanf("%d", &directed);
    for (i = 0; i < e; i++) {
        scanf("%d%d", &u, &v);
        insertEdge(u, v);
    }
    printf("Adjacency matrix:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) printf("%d ", matrix[i][j]);
        printf("\n");
    }
    printf("Adjacency lists:\n");
    for (i = 0; i < n; i++) {
        struct Node *p = list[i];
        printf("%d: ", i);
        while (p) { printf("%d ", p->vertex); p = p->next; }
        printf("\n");
    }
    for (i = 0; i < n; i++) {
        indeg = outdeg = 0;
        for (j = 0; j < n; j++) {
            outdeg += matrix[i][j];
            indeg += matrix[j][i];
        }
        if (directed) printf("Vertex %d: In=%d Out=%d\n", i, indeg, outdeg);
        else { printf("Vertex %d: Degree=%d\n", i, outdeg); degreeSum += outdeg; }
    }
    if (!directed)
        printf("Edges = degree sum / 2: %d = %d / 2\n", edges, degreeSum);
    printf("Is empty: %s\n", isEmpty() ? "Yes" : "No");
    printf("Matrix cells: %d\nList storage estimate: %d\n", n * n, n + (directed ? edges : 2 * edges));
    printf("Sparse graph: Adjacency list is better\n");
    printf("Adjacent(0,1): %s\n", adjacent(0, 1) ? "Yes" : "No");
    printf("Enter edge to delete (u v): ");
    scanf("%d%d", &u, &v);
    deleteEdge(u, v);
    printf("Edge deleted if it existed\n");
    return 0;
}
