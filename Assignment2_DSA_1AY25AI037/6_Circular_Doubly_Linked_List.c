/* B6: Circular doubly linked list with a head node */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *llink, *rlink;
} Node;

Node *newNode(int x) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (!p) { printf("Memory allocation failed.\n"); exit(1); }
    p->data = x; p->llink = p->rlink = NULL; return p;
}
void dinsert(Node *node, Node *newnode) {
    newnode->rlink = node->rlink;
    newnode->llink = node;
    node->rlink->llink = newnode;
    node->rlink = newnode;
}
void ddelete(Node *head, Node *deleted) {
    if (deleted == head) { printf("Cannot delete the head node.\n"); return; }
    if (deleted == NULL || deleted == head) return;
    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;
    free(deleted);
}
void displayForward(Node *head) {
    Node *p = head->rlink;
    printf("Forward: ");
    if (p == head) printf("EMPTY");
    while (p != head) { printf("%d ", p->data); p = p->rlink; }
    printf("\n");
}
void displayBackward(Node *head) {
    Node *p = head->llink;
    printf("Backward: ");
    if (p == head) printf("EMPTY");
    while (p != head) { printf("%d ", p->data); p = p->llink; }
    printf("\n");
}
int verify(Node *head) {
    Node *p = head;
    do {
        if (p != p->llink->rlink || p != p->rlink->llink) return 0;
        p = p->rlink;
    } while (p != head);
    return 1;
}
Node *findNode(Node *head, int key) {
    Node *p = head->rlink;
    while (p != head) { if (p->data == key) return p; p = p->rlink; }
    return NULL;
}
int main(void) {
    Node *head = newNode(-1);
    int choice, x, key;
    head->llink = head->rlink = head;
    do {
        printf("\n1.Insert at end 2.Insert after value 3.Delete value\n");
        printf("4.Display forward/backward 5.Verify links 6.Delete all 7.Try delete head 8.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter value: "); scanf("%d", &x);
                dinsert(head->llink, newNode(x)); break;
            case 2:
                printf("Enter existing value and new value: "); scanf("%d%d", &key, &x);
                { Node *p = findNode(head, key);
                  if (p) dinsert(p, newNode(x)); else printf("Value not found.\n"); }
                break;
            case 3:
                printf("Enter value to delete: "); scanf("%d", &key);
                { Node *p = findNode(head, key);
                  if (p) ddelete(head, p); else printf("Value not found.\n"); }
                break;
            case 4: displayForward(head); displayBackward(head); break;
            case 5: printf(verify(head) ? "List links are correct.\n" : "List links are incorrect.\n"); break;
            case 6:
                while (head->rlink != head) ddelete(head, head->rlink);
                printf("All data nodes deleted.\n"); break;
            case 7: ddelete(head, head); break;
            case 8: break;
            default: printf("Invalid choice.\n");
        }
        if (choice != 8) printf("Verify: %s\n", verify(head) ? "OK" : "FAILED");
    } while (choice != 8);
    while (head->rlink != head) ddelete(head, head->rlink);
    free(head);
    return 0;
}
