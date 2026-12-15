/* B3: Multiple stacks sharing one array of 12 locations.
   The array is repacked after a push when space is available.
   This shifts neighbouring stacks and keeps each stack in order. */
#include <stdio.h>
#define MEMORY_SIZE 12
#define MAX_STACKS 10

int memory[MEMORY_SIZE], boundary[MAX_STACKS + 1], top[MAX_STACKS];
int count[MAX_STACKS], n;

void rebuild(void) {
    int temp[MEMORY_SIZE], i, j, pos = 0;
    for (i = 0; i < MEMORY_SIZE; i++) temp[i] = -1;
    boundary[0] = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < count[i]; j++) temp[pos++] = memory[boundary[i] + j];
        boundary[i + 1] = pos;
        top[i] = (count[i] == 0) ? boundary[i] - 1 : boundary[i + 1] - 1;
    }
    for (i = 0; i < MEMORY_SIZE; i++) memory[i] = temp[i];
}
void show(void) {
    int i;
    printf("top[]: ");
    for (i = 0; i < n; i++) printf("%d ", top[i]);
    printf("\nboundary[]: ");
    for (i = 0; i <= n; i++) printf("%d ", boundary[i]);
    printf("\nmemory[]: ");
    for (i = 0; i < MEMORY_SIZE; i++) {
        if (memory[i] == -1) printf("_ ");
        else printf("%d ", memory[i]);
    }
    printf("\n");
}
void add(int stack, int item) {
    int i, used = 0;
    if (stack < 0 || stack >= n) { printf("Invalid stack number.\n"); return; }
    for (i = 0; i < n; i++) used += count[i];
    if (used == MEMORY_SIZE) { printf("memory full\n"); return; }
    /* Rebuild shifts the neighbouring stack blocks to create one free cell. */
    memory[boundary[stack] + count[stack]] = item;
    count[stack]++;
    rebuild();
    printf("%d pushed into stack %d.\n", item, stack);
}
void deleteItem(int stack) {
    if (stack < 0 || stack >= n) { printf("Invalid stack number.\n"); return; }
    if (count[stack] == 0) { printf("Stack is empty.\n"); return; }
    printf("Deleted: %d\n", memory[top[stack]]);
    count[stack]--;
    rebuild();
}
int main(void) {
    int i, choice, stack, item;
    for (i = 0; i < MEMORY_SIZE; i++) memory[i] = -1;
    printf("Enter number of stacks (maximum %d): ", MAX_STACKS);
    scanf("%d", &n);
    if (n < 1 || n > MAX_STACKS) { printf("Invalid number of stacks.\n"); return 0; }
    for (i = 0; i < n; i++) count[i] = 0;
    rebuild();
    do {
        printf("\n1.Push  2.Pop  3.Display memory  4.Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("Enter stack number (0 to %d) and item: ", n - 1);
            scanf("%d%d", &stack, &item);
            add(stack, item);
            show();
        } else if (choice == 2) {
            printf("Enter stack number: "); scanf("%d", &stack);
            deleteItem(stack);
            show();
        } else if (choice == 3) show();
        else if (choice != 4) printf("Invalid choice.\n");
    } while (choice != 4);
    return 0;
}
