#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
} Job;

typedef struct {
    Job *a;
    int front, rear, count, capacity;
} Queue;

void init(Queue *q) {
    q->capacity = 4;
    q->a = (Job *)malloc(q->capacity * sizeof(Job));
    q->front = 0; q->rear = -1; q->count = 0;
}
void display(Queue *q) {
    int i;
    if (q->count == 0) { printf("Queue is empty.\n"); return; }
    printf("Jobs in queue:\n");
    for (i = 0; i < q->count; i++) {
        int pos = (q->front + i) % q->capacity;
        printf("ID: %d  Name: %s\n", q->a[pos].id, q->a[pos].name);
    }
}
void resizeQueue(Queue *q) {
    int i, old = q->capacity, newCap = old * 2;
    Job *b = (Job *)malloc(newCap * sizeof(Job));
    if (!b) { printf("Memory allocation failed.\n"); exit(1); }
    for (i = 0; i < q->count; i++)
        b[i] = q->a[(q->front + i) % q->capacity];
    free(q->a);
    q->a = b; q->capacity = newCap;
    q->front = 0; q->rear = q->count - 1;
    printf("Queue resized from %d to %d.\n", old, newCap);
}
void addJob(Queue *q) {
    Job j;
    printf("Enter job ID: "); scanf("%d", &j.id);
    printf("Enter job name: "); scanf(" %49[^\n]", j.name);
    if (q->count == q->capacity) resizeQueue(q);
    q->rear = (q->rear + 1) % q->capacity;
    q->a[q->rear] = j; q->count++;
    printf("Job added.\n");
}
void processJob(Queue *q) {
    if (q->count == 0) { printf("Queue is empty.\n"); return; }
    printf("Processing job %d - %s\n", q->a[q->front].id, q->a[q->front].name);
    q->front = (q->front + 1) % q->capacity;
    q->count--;
    if (q->count == 0) { q->front = 0; q->rear = -1; }
}
int main(void) {
    Queue q;
    int choice;
    init(&q);
    do {
        printf("\n1.Add job  2.Process job  3.Display queue  4.Show front/rear/capacity  5.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        switch (choice) {
            case 1: addJob(&q); break;
            case 2: processJob(&q); break;
            case 3: display(&q); break;
            case 4:
                printf("Front: %d  Rear: %d  Capacity: %d  Count: %d\n",
                        q.front, q.rear, q.capacity, q.count);
                break;
            case 5: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);
    free(q.a);
    return 0;
}
