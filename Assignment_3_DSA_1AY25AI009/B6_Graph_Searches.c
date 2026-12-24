#include <stdio.h>
#include <stdlib.h>

struct Node {
    int vertex;
    struct Node *next;
};

struct Node *adj[50];
int visited[50], n;

void addOne(int u, int v) {
    struct Node *p = malloc(sizeof(struct Node));
    struct Node **q = &adj[u];
    p->vertex = v;
    while (*q && (*q)->vertex < v) q = &(*q)->next;
    p->next = *q;
    *q = p;
}

void addEdge(int u, int v) {
    addOne(u, v);
    addOne(v, u);
}

void dfs(int v) {
    struct Node *p;
    visited[v] = 1;
    printf("%d ", v);
    for (p = adj[v]; p; p = p->next)
        if (!visited[p->vertex]) dfs(p->vertex);
}

void bfs(int start) {
    int q[50], f = 0, r = 0, v;
    struct Node *p;
    for (v = 0; v < n; v++) visited[v] = 0;
    q[r++] = start; visited[start] = 1;
    while (f < r) {
        v = q[f++];
        printf("%d ", v);
        for (p = adj[v]; p; p = p->next)
            if (!visited[p->vertex]) {
                visited[p->vertex] = 1;
                q[r++] = p->vertex;
            }
    }
}

void components() {
    int i, count = 0;
    for (i = 0; i < n; i++) visited[i] = 0;
    for (i = 0; i < n; i++)
        if (!visited[i]) {
            count++;
            printf("Component %d: ", count);
            dfs(i);
            printf("\n");
        }
    printf("Number of components: %d\n", count);
}

void dfsTree(int v, int *edges) {
    struct Node *p;
    visited[v] = 1;
    for (p = adj[v]; p; p = p->next)
        if (!visited[p->vertex]) {
            printf("%d-%d ", v, p->vertex);
            (*edges)++;
            dfsTree(p->vertex, edges);
        }
}

void bfsTree(int start) {
    int q[50], f = 0, r = 0, v;
    int edges = 0;
    struct Node *p;
    for (v = 0; v < n; v++) visited[v] = 0;
    q[r++] = start; visited[start] = 1;
    while (f < r) {
        v = q[f++];
        for (p = adj[v]; p; p = p->next)
            if (!visited[p->vertex]) {
                visited[p->vertex] = 1;
                q[r++] = p->vertex;
                printf("%d-%d ", v, p->vertex);
                edges++;
            }
    }
    printf("\nBFS tree edges: %d\n", edges);
}

int main() {
    int e, u, v, i, edges = 0;
    printf("Enter vertices and edges: ");
    scanf("%d%d", &n, &e);
    printf("Enter edges:\n");
    for (i = 0; i < e; i++) {
        scanf("%d%d", &u, &v);
        addEdge(u, v);
    }
    for (i = 0; i < n; i++) visited[i] = 0;
    printf("DFS from 0: "); dfs(0);
    printf("\nBFS from 0: "); bfs(0);
    printf("\nConnected components:\n"); components();
    for (i = 0; i < n; i++) visited[i] = 0;
    printf("DFS tree edges: ");
    dfsTree(0, &edges);
    printf("\nDFS tree edge count: %d\n", edges);
    bfsTree(0);
    return 0;
}
