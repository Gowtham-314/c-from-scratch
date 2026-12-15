/*
    B4. Chain Toolkit: singly linked lists, linked stack and queue

    (a) Chain operations: Write a menu-driven program on a chain of integers with:
    • insert at front, at end, and after a given key;
    • delete by key, covering both the first-node case and the middle-node case;
    • search, display and length;
    • invert (in place, with lead / middle / trail pointers);
    • concatenate of two chains.

    (b) Palindrome check: Read a word and put its characters in a linked stack and in a linked
    queue. Pop from the stack and dequeue from the queue together and compare, to decide
    whether the word is a palindrome. Free every node when you finish.
    
 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Node structure for singly linked list
struct Node {
    int data;
    struct Node *next;
};

// Create a new node
struct Node* createNode(int value) {
    struct Node *newnode;

    newnode = (struct Node*)malloc(sizeof(struct Node));

    if (newnode == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    newnode->data = value;
    newnode->next = NULL;

    return newnode;
}

// Insert at front
void insertFront(struct Node **head, int value) {
    struct Node *newnode = createNode(value);

    newnode->next = *head;
    *head = newnode;

    printf("Node inserted at front\n");
}

// Insert at end
void insertEnd(struct Node **head, int value) {
    struct Node *newnode = createNode(value);
    struct Node *temp;

    if (*head == NULL) {
        *head = newnode;
    }
    else {
        temp = *head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newnode;
    }

    printf("Node inserted at end\n");
}

// Insert after a given key
void insertAfter(struct Node *head, int key, int value) {
    struct Node *temp = head;

    while (temp != NULL && temp->data != key)
        temp = temp->next;

    if (temp == NULL) {
        printf("Key not found\n");
        return;
    }

    struct Node *newnode = createNode(value);

    newnode->next = temp->next;
    temp->next = newnode;

    printf("Node inserted successfully\n");
}

// Delete node by key
void deleteKey(struct Node **head, int key) {
    struct Node *temp = *head;
    struct Node *prev = NULL;

    if (*head == NULL) {
        printf("List is empty\n");
        return;
    }

    // Delete first node
    if (temp->data == key) {
        *head = temp->next;
        free(temp);

        printf("First node deleted\n");
        return;
    }

    // Search for the key
    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Key not found\n");
        return;
    }

    // Delete middle or last node
    prev->next = temp->next;

    free(temp);

    printf("Node deleted successfully\n");
}

// Search an element
void search(struct Node *head, int key) {
    int position = 1;

    while (head != NULL) {
        if (head->data == key) {
            printf("Element found at position %d\n", position);
            return;
        }

        head = head->next;
        position++;
    }

    printf("Element not found\n");
}

// Display linked list
void display(struct Node *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return;
    }

    printf("Linked List: ");

    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }

    printf("NULL\n");
}

// Find length of linked list
void length(struct Node *head) {
    int count = 0;

    while (head != NULL) {
        count++;
        head = head->next;
    }

    printf("Length of list = %d\n", count);
}

// Reverse linked list using lead, middle and trail
void invert(struct Node **head) {
    struct Node *lead = *head;
    struct Node *middle = NULL;
    struct Node *trail = NULL;

    while (lead != NULL) {
        trail = middle;
        middle = lead;
        lead = lead->next;

        middle->next = trail;
    }

    *head = middle;

    printf("Linked list inverted\n");
}

// Concatenate two linked lists
void concatenate(struct Node **head1, struct Node *head2) {
    struct Node *temp;

    if (*head1 == NULL) {
        *head1 = head2;
        return;
    }

    temp = *head1;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = head2;

    printf("Two lists concatenated\n");
}

// Free all linked list nodes
void freeList(struct Node *head) {
    struct Node *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// ======================================
// PART B: PALINDROME USING LINKED STACK
// AND LINKED QUEUE
// ======================================

struct CharNode {
    char data;
    struct CharNode *next;
};

// Push into linked stack
void push(struct CharNode **top, char ch) {
    struct CharNode *newnode;

    newnode = (struct CharNode*)malloc(sizeof(struct CharNode));

    if (newnode == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    newnode->data = ch;
    newnode->next = *top;

    *top = newnode;
}

// Pop from linked stack
char pop(struct CharNode **top) {
    struct CharNode *temp;
    char ch;

    temp = *top;
    ch = temp->data;

    *top = temp->next;

    free(temp);

    return ch;
}

// Insert into linked queue
void enqueue(struct CharNode **front,
             struct CharNode **rear, char ch) {

    struct CharNode *newnode;

    newnode = (struct CharNode*)malloc(sizeof(struct CharNode));

    if (newnode == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    newnode->data = ch;
    newnode->next = NULL;

    if (*rear == NULL) {
        *front = *rear = newnode;
    }
    else {
        (*rear)->next = newnode;
        *rear = newnode;
    }
}

// Delete from linked queue
char dequeue(struct CharNode **front,
             struct CharNode **rear) {

    struct CharNode *temp;
    char ch;

    temp = *front;
    ch = temp->data;

    *front = temp->next;

    if (*front == NULL)
        *rear = NULL;

    free(temp);

    return ch;
}

// Check palindrome
void palindrome() {
    struct CharNode *top = NULL;
    struct CharNode *front = NULL;
    struct CharNode *rear = NULL;

    char word[100];
    int i, flag = 1;

    printf("Enter a word: ");
    scanf("%99s", word);

    // Insert characters into stack and queue
    for (i = 0; word[i] != '\0'; i++) {
        push(&top, word[i]);

        enqueue(&front, &rear, word[i]);
    }

    // Compare stack and queue characters
    while (top != NULL && front != NULL) {

        char a = pop(&top);
        char b = dequeue(&front, &rear);

        if (a != b)
            flag = 0;
    }

    if (flag == 1)
        printf("%s is a Palindrome\n", word);
    else
        printf("%s is Not a Palindrome\n", word);
}

// Main function
int main() {
    struct Node *head1 = NULL;
    struct Node *head2 = NULL;

    int choice, value, key;

    do {
        printf("\n===== CHAIN TOOLKIT =====\n");

        printf("1. Insert at Front\n");
        printf("2. Insert at End\n");
        printf("3. Insert After Key\n");
        printf("4. Delete by Key\n");
        printf("5. Search\n");
        printf("6. Display\n");
        printf("7. Length\n");
        printf("8. Invert List\n");
        printf("9. Create Second List\n");
        printf("10. Concatenate Lists\n");
        printf("11. Palindrome Check\n");
        printf("12. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {

            case 1:
                printf("Enter value: ");
                scanf("%d", &value);

                insertFront(&head1, value);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &value);

                insertEnd(&head1, value);
                break;

            case 3:
                printf("Enter key and new value: ");
                scanf("%d%d", &key, &value);

                insertAfter(head1, key, value);
                break;

            case 4:
                printf("Enter key to delete: ");
                scanf("%d", &key);

                deleteKey(&head1, key);
                break;

            case 5:
                printf("Enter value to search: ");
                scanf("%d", &key);

                search(head1, key);
                break;

            case 6:
                display(head1);
                break;

            case 7:
                length(head1);
                break;

            case 8:
                invert(&head1);
                display(head1);
                break;

            case 9: {
                int n, i;

                freeList(head2);
                head2 = NULL;

                printf("Enter number of nodes in second list: ");
                scanf("%d", &n);

                for (i = 0; i < n; i++) {
                    printf("Enter value: ");
                    scanf("%d", &value);

                    insertEnd(&head2, value);
                }

                printf("Second list created\n");
                break;
            }

            case 10:
                concatenate(&head1, head2);
                head2 = NULL;

                display(head1);
                break;

            case 11:
                palindrome();
                break;

            case 12:
                printf("Exiting program\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 12);

    freeList(head1);
    freeList(head2);

    return 0;
}
