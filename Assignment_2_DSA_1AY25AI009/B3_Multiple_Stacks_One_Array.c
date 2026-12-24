#include <stdio.h>
#include <stdlib.h>

#define MEMORY_SIZE 12
#define MAX_STACKS 10

int memory[MEMORY_SIZE];
int top[MAX_STACKS], boundary[MAX_STACKS];
int n;

void showState(void) {
    int i;
    printf("\ntop[]: ");
    for (i = 0; i < n; i++) printf("%d ", top[i]);
    printf("\nboundary[]: ");
    for (i = 0; i < n; i++) printf("%d ", boundary[i]);
    printf("\nmemory: ");
    for (i = 0; i < MEMORY_SIZE; i++) {
        if (memory[i] == -999999) printf("_ ");
        else printf("%d ", memory[i]);
    }
    printf("\n");
}


int makeRoom(int target) {
    int sizes[MAX_STACKS], caps[MAX_STACKS];
    int data[MAX_STACKS][MEMORY_SIZE];
    int i, j, pos = 0, used = 0, extra;
    for (i = 0; i < n; i++) {
        int start = (i == 0) ? 0 : boundary[i - 1] + 1;
        sizes[i] = top[i] - start + 1;
        if (sizes[i] < 0) sizes[i] = 0;
        for (j = 0; j < sizes[i]; j++) data[i][j] = memory[start + j];
        used += sizes[i];
        caps[i] = sizes[i];
    }
    if (used == MEMORY_SIZE) return 0;

    caps[target]++;
    extra = MEMORY_SIZE - used - 1;

    for (i = 0; i < extra; i++)
        caps[(n - 1 - (i % n) + n) % n]++;

    for (i = 0; i < MEMORY_SIZE; i++) memory[i] = -999999;
    for (i = 0; i < n; i++) {
        int start = pos;
        for (j = 0; j < sizes[i]; j++) memory[pos + j] = data[i][j];
        top[i] = start + sizes[i] - 1;
        pos += caps[i];
        boundary[i] = pos - 1;
    }
    return 1;
}
void add(int stackNo, int item) {
    int i, start;
    if (stackNo < 0 || stackNo >= n) { printf("Invalid stack number.\n"); return; }
    start = (stackNo == 0) ? 0 : boundary[stackNo - 1] + 1;
    if (top[stackNo] + 1 >= boundary[stackNo] + 1) {
        printf("Stack %d is full; shifting neighbouring stacks...\n", stackNo);
        if (!makeRoom(stackNo)) { printf("memory full\n"); return; }
        start = (stackNo == 0) ? 0 : boundary[stackNo - 1] + 1;
    }
    if (top[stackNo] + 1 < MEMORY_SIZE) memory[++top[stackNo]] = item;
    else printf("memory full\n");
    (void)start;
}
void deleteStack(int stackNo) {
    int start;
    if (stackNo < 0 || stackNo >= n) { printf("Invalid stack number.\n"); return; }
    start = (stackNo == 0) ? 0 : boundary[stackNo - 1] + 1;
    if (top[stackNo] < start) { printf("Stack is empty.\n"); return; }
    memory[top[stackNo]--] = -999999;
}
int main(void) {
    int i, choice, s, item;
    printf("Enter number of stacks (1-%d): ", MAX_STACKS);
    scanf("%d", &n);
    if (n < 1 || n > MAX_STACKS || n > MEMORY_SIZE) {
        printf("Invalid number of stacks.\n"); return 1;
    }
    for (i = 0; i < MEMORY_SIZE; i++) memory[i] = -999999;
    for (i = 0; i < n; i++) {
        boundary[i] = ((i + 1) * MEMORY_SIZE / n) - 1;
        top[i] = (i == 0) ? -1 : boundary[i - 1];
    }
    do {
        printf("\n1.Push  2.Pop  3.Display state  4.Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Stack number (0 to %d) and item: ", n - 1);
            scanf("%d%d", &s, &item); add(s, item); showState();
        } else if (choice == 2) {
            printf("Stack number: "); scanf("%d", &s); deleteStack(s); showState();
        } else if (choice == 3) showState();
    } while (choice != 4);
    return 0;
}
