/* B4: Singly linked chain operations and linked stack/queue palindrome check */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

Node *newNode(int x) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (!p) { printf("Memory allocation failed.\n"); exit(1); }
    p->data = x; p->next = NULL; return p;
}
void insertFront(Node **head, int x) {
    Node *p = newNode(x); p->next = *head; *head = p;
}
void insertEnd(Node **head, int x) {
    Node *p = newNode(x), *t;
    if (*head == NULL) { *head = p; return; }
    t = *head; while (t->next) t = t->next; t->next = p;
}
void insertAfter(Node *head, int key, int x) {
    Node *t = head;
    while (t && t->data != key) t = t->next;
    if (!t) { printf("Key not found.\n"); return; }
    { Node *p = newNode(x); p->next = t->next; t->next = p; }
}
void deleteKey(Node **head, int key) {
    Node *t = *head, *prev = NULL;
    while (t && t->data != key) { prev = t; t = t->next; }
    if (!t) { printf("Key not found.\n"); return; }
    if (prev == NULL) *head = t->next;
    else prev->next = t->next;
    free(t); printf("Node deleted.\n");
}
void search(Node *head, int key) {
    int pos = 1;
    while (head) {
        if (head->data == key) { printf("Found at position %d.\n", pos); return; }
        head = head->next; pos++;
    }
    printf("Not found.\n");
}
void display(Node *head) {
    if (!head) printf("List is empty.");
    while (head) { printf("%d -> ", head->data); head = head->next; }
    printf("NULL\n");
}
int length(Node *head) {
    int n = 0; while (head) { n++; head = head->next; } return n;
}
void invert(Node **head) {
    Node *lead = *head, *middle = NULL, *trail = NULL;
    while (lead) {
        trail = middle; middle = lead; lead = lead->next; middle->next = trail;
    }
    *head = middle;
}
void concatenate(Node **a, Node *b) {
    Node *t;
    if (*a == NULL) { *a = b; return; }
    t = *a; while (t->next) t = t->next; t->next = b;
}
void freeList(Node *head) {
    Node *t; while (head) { t = head; head = head->next; free(t); }
}

/* Linked stack and linked queue used by the palindrome operation. */
typedef struct CNode { char ch; struct CNode *next; } CNode;
void palindrome(void) {
    char word[100]; int ok = 1; CNode *stack = NULL, *front = NULL, *rear = NULL;
    printf("Enter a word: "); scanf("%99s", word);
    for (int i = 0; word[i] != '\0'; i++) {
        CNode *s = (CNode *)malloc(sizeof(CNode));
        CNode *q = (CNode *)malloc(sizeof(CNode));
        if (!s || !q) { printf("Memory allocation failed.\n"); exit(1); }
        s->ch = word[i]; s->next = stack; stack = s;
        q->ch = word[i]; q->next = NULL;
        if (!rear) front = rear = q; else { rear->next = q; rear = q; }
    }
    while (stack && front) {
        CNode *s = stack, *q = front;
        if (s->ch != q->ch) ok = 0;
        stack = stack->next; front = front->next;
        free(s); free(q);
    }
    if (ok) printf("Palindrome.\n"); else printf("Not a palindrome.\n");
}
int main(void) {
    Node *head = NULL, *second = NULL;
    int choice, x, key;
    do {
        printf("\n1.Insert front 2.Insert end 3.Insert after key\n");
        printf("4.Delete key 5.Search 6.Display 7.Length 8.Invert\n");
        printf("9.Concatenate second chain 10.Create second chain 11.Palindrome 12.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: printf("Value: "); scanf("%d", &x); insertFront(&head, x); break;
            case 2: printf("Value: "); scanf("%d", &x); insertEnd(&head, x); break;
            case 3: printf("Key and new value: "); scanf("%d%d", &key, &x); insertAfter(head, key, x); break;
            case 4: printf("Key: "); scanf("%d", &key); deleteKey(&head, key); break;
            case 5: printf("Key: "); scanf("%d", &key); search(head, key); break;
            case 6: display(head); break;
            case 7: printf("Length = %d\n", length(head)); break;
            case 8: invert(&head); printf("List inverted.\n"); break;
            case 9: concatenate(&head, second); second = NULL; printf("Chains concatenated.\n"); break;
            case 10:
                freeList(second); second = NULL;
                printf("Enter number of nodes in second chain: "); scanf("%d", &x);
                for (int i = 0, v; i < x; i++) { printf("Value: "); scanf("%d", &v); insertEnd(&second, v); }
                break;
            case 11: palindrome(); break;
            case 12: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 12);
    freeList(head); freeList(second);
    return 0;
}
