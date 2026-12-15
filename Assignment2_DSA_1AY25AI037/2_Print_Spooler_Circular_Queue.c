/*
    B2. Print Spooler: circular queue using a dynamic array
    
    Build a circular queue of print jobs (an integer job id plus a name).
    • Start with capacity 4.
    • Menu: add job, process job, display queue, show front, rear and capacity, exit.
    • When the queue is full, double the capacity and copy the elements in queue order.
    Handle both the case where the queue has wrapped around and the case where it has
    not.
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_SIZE 4

// Structure for a print job
struct Job {
    int id;
    char name[50];
};

// Structure for circular queue
struct Queue {
    struct Job *job;
    int front;
    int rear;
    int count;
    int capacity;
};

// Initialize queue
void initialize(struct Queue *q) {
    q->capacity = INITIAL_SIZE;
    q->front = 0;
    q->rear = -1;
    q->count = 0;

    q->job = (struct Job *)malloc(
        q->capacity * sizeof(struct Job));

    if (q->job == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
}

// Display queue elements
void display(struct Queue *q) {
    int i, index;

    if (q->count == 0) {
        printf("Queue is empty\n");
        return;
    }

    printf("\nPrint Jobs:\n");

    for (i = 0; i < q->count; i++) {
        index = (q->front + i) % q->capacity;

        printf("Job ID: %d  Name: %s\n",
               q->job[index].id,
               q->job[index].name);
    }
}

// Double queue capacity
void resize(struct Queue *q) {
    int i;
    int oldCapacity = q->capacity;

    struct Job *newJob = (struct Job *)malloc(
        2 * oldCapacity * sizeof(struct Job));

    if (newJob == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    // Copy jobs in correct queue order
    for (i = 0; i < q->count; i++) {
        newJob[i] = q->job[
            (q->front + i) % oldCapacity
        ];
    }

    free(q->job);

    q->job = newJob;
    q->capacity = 2 * oldCapacity;

    q->front = 0;
    q->rear = q->count - 1;

    printf("\nQueue resized from %d to %d\n",
           oldCapacity, q->capacity);
}

// Add a print job
void addJob(struct Queue *q) {

    // Check whether queue is full
    if (q->count == q->capacity) {
        printf("\nQueue is full. Resizing...\n");
        resize(q);
    }

    printf("Enter Job ID: ");
    scanf("%d", &q->job[0].id);

    printf("Enter Job Name: ");

    // Read job name into a temporary variable
    char name[50];
    scanf(" %49[^\n]", name);

    q->rear = (q->rear + 1) % q->capacity;

    q->job[q->rear].id = q->job[0].id;
    strcpy(q->job[q->rear].name, name);

    q->count++;

    printf("Job added successfully\n");
}

// Process a print job
void processJob(struct Queue *q) {

    if (q->count == 0) {
        printf("Queue is empty. No job to process\n");
        return;
    }

    printf("\nProcessing Job:\n");
    printf("Job ID: %d\n", q->job[q->front].id);
    printf("Job Name: %s\n", q->job[q->front].name);

    q->front = (q->front + 1) % q->capacity;

    q->count--;

    // Reset queue when empty
    if (q->count == 0) {
        q->front = 0;
        q->rear = -1;
    }

    printf("Job processed successfully\n");
}

// Display front, rear and capacity
void showStatus(struct Queue *q) {

    if (q->count == 0) {
        printf("Queue is empty\n");
        printf("Front = -1\n");
        printf("Rear = -1\n");
    }
    else {
        printf("Front = %d\n", q->front);
        printf("Rear = %d\n", q->rear);
    }

    printf("Capacity = %d\n", q->capacity);
}

// Main function
int main() {

    struct Queue q;
    int choice;

    initialize(&q);

    do {
        printf("\n===== PRINT SPOOLER =====\n");
        printf("1. Add Job\n");
        printf("2. Process Job\n");
        printf("3. Display Queue\n");
        printf("4. Show Front, Rear and Capacity\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                addJob(&q);
                break;

            case 2:
                processJob(&q);
                break;

            case 3:
                display(&q);
                break;

            case 4:
                showStatus(&q);
                break;

            case 5:
                printf("Exiting Print Spooler\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 5);

    free(q.job);

    return 0;
}