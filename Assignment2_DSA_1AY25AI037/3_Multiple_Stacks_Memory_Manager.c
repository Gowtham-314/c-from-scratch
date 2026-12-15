/*
    B3. Memory Manager for Several Stacks: multiple stacks in one array

    Implement n stacks (the user enters n) inside a single memory[MEMORY_SIZE] array, with
    MEMORY_SIZE = 12 for the demo.
    • Use boundary[] and top[], with add(i, item) and delete(i).
    • Implement stack_full(i): look to the right for free space and shift neighbouring stacks,
    then look to the left, and report "memory full" only if both fail.
    • After every operation print top[], boundary[] and the memory contents.

 */


#include <stdio.h>

#define MEMORY_SIZE 12
#define MAX_STACKS 10

int memory[MEMORY_SIZE];
int boundary[MAX_STACKS + 1];
int top[MAX_STACKS];

int n;

// Display memory and stack information
void display() {
    int i;

    printf("\nTop Array: ");
    for (i = 0; i < n; i++)
        printf("%d ", top[i]);

    printf("\nBoundary Array: ");
    for (i = 0; i <= n; i++)
        printf("%d ", boundary[i]);

    printf("\nMemory Array: ");
    for (i = 0; i < MEMORY_SIZE; i++) {
        if (memory[i] == -1)
            printf("_ ");
        else
            printf("%d ", memory[i]);
    }

    printf("\n");
}

// Shift stacks towards right
void shiftRight(int start, int end) {
    int i, j;

    for (i = end; i >= start; i--) {

        // Move stack elements one position right
        for (j = top[i]; j >= boundary[i]; j--) {
            memory[j + 1] = memory[j];
        }

        boundary[i]++;
        top[i]++;
    }
}

// Shift stacks towards left
void shiftLeft(int start, int end) {
    int i, j;

    for (i = start; i <= end; i++) {

        // Move stack elements one position left
        for (j = boundary[i]; j <= top[i]; j++) {
            memory[j - 1] = memory[j];
        }

        boundary[i]--;
        top[i]--;
    }
}

// Check whether stack needs extra space
int stack_full(int i) {
    int j;

    // Check whether free space is available on right
    for (j = i + 1; j < n; j++) {

        if (top[j] + 1 < boundary[j + 1]) {

            printf("\nFree space found on right.\n");

            shiftRight(i + 1, j);

            return 1;
        }
    }

    // Check free space at the end of memory
    if (top[n - 1] < MEMORY_SIZE - 1 &&
        i < n - 1) {

        printf("\nFree space found at the end.\n");

        shiftRight(i + 1, n - 1);

        return 1;
    }

    // Check whether free space is available on left
    for (j = i - 1; j >= 0; j--) {

        if (boundary[j] >
            (j == 0 ? 0 : top[j - 1] + 1)) {

            printf("\nFree space found on left.\n");

            shiftLeft(j, i);

            return 1;
        }
    }

    printf("\nMemory full!\n");

    return 0;
}

// Add an element into stack i
void add(int i, int item) {

    if (i < 0 || i >= n) {
        printf("Invalid stack number.\n");
        return;
    }

    // Check whether stack has space
    if (top[i] + 1 >= boundary[i + 1]) {

        if (!stack_full(i))
            return;
    }

    top[i]++;

    memory[top[i]] = item;

    printf("\n%d inserted into Stack %d\n", item, i);
}

// Delete an element from stack i
void delete(int i) {

    if (i < 0 || i >= n) {
        printf("Invalid stack number.\n");
        return;
    }

    if (top[i] < boundary[i]) {
        printf("\nStack %d is empty.\n", i);
        return;
    }

    printf("\nDeleted element: %d\n", memory[top[i]]);

    memory[top[i]] = -1;

    top[i]--;
}

// Main function
int main() {

    int i, choice, stack, item;

    // Initialize memory
    for (i = 0; i < MEMORY_SIZE; i++)
        memory[i] = -1;

    printf("Enter number of stacks: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX_STACKS || n > MEMORY_SIZE) {
        printf("Invalid number of stacks.\n");
        return 0;
    }

    // Divide memory equally among stacks
    for (i = 0; i <= n; i++)
        boundary[i] = (i * MEMORY_SIZE) / n;

    for (i = 0; i < n; i++)
        top[i] = boundary[i] - 1;

    printf("\nInitial Memory Status:\n");
    display();

    do {

        printf("\n===== MULTIPLE STACK MEMORY MANAGER =====\n");
        printf("1. Push (Add)\n");
        printf("2. Pop (Delete)\n");
        printf("3. Display Memory\n");
        printf("4. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter stack number (0 to %d): ", n - 1);
                scanf("%d", &stack);

                printf("Enter item: ");
                scanf("%d", &item);

                add(stack, item);

                display();
                break;

            case 2:
                printf("Enter stack number (0 to %d): ", n - 1);
                scanf("%d", &stack);

                delete(stack);

                display();
                break;

            case 3:
                display();
                break;

            case 4:
                printf("\nExiting program.\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice != 4);

    return 0;
}
