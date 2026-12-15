/*   B6. Circular Doubly Linked List 

    Implement a circular doubly linked list with a head node.
    • dinsert(node, newnode) and ddelete(node, deleted). The delete function must refuse to 
        delete the head node.
    • Display the list forward, then backward.
    • A verify() function that checks ptr == ptr->llink->rlink == ptr->rlink->llink for every 
        node
    • Handle the empty list, where the head points to itself both ways.

    Test:
    • Insert 10, 20 and 30, then insert 25 after 20.
    • Delete 20.
    • Try deleting the head.
    • Delete everything and display the empty list.

*/


#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *llink;
    struct node *rlink;
};

typedef struct node *NODE;

/* Create a new node */
NODE createNode(int value)
{
    NODE temp;

    temp = (NODE)malloc(sizeof(struct node));

    if (temp == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    temp->data = value;
    temp->llink = NULL;
    temp->rlink = NULL;

    return temp;
}

/* Initialize head node */
NODE createHead()
{
    NODE head;

    head = createNode(0);

    head->llink = head;
    head->rlink = head;

    return head;
}

/* Insert newnode after node */
void dinsert(NODE node, NODE newnode)
{
    newnode->rlink = node->rlink;
    newnode->llink = node;

    node->rlink->llink = newnode;
    node->rlink = newnode;
}

/* Delete a node */
void ddelete(NODE head, NODE deleted)
{
    if (deleted == head)
    {
        printf("Cannot delete the head node!\n");
        return;
    }

    if (deleted == NULL)
    {
        printf("Invalid node!\n");
        return;
    }

    deleted->llink->rlink = deleted->rlink;
    deleted->rlink->llink = deleted->llink;

    printf("Deleted: %d\n", deleted->data);

    free(deleted);
}

/* Display forward */
void displayForward(NODE head)
{
    NODE temp;

    printf("Forward: ");

    temp = head->rlink;

    if (temp == head)
    {
        printf("List is empty");
    }
    else
    {
        while (temp != head)
        {
            printf("%d ", temp->data);
            temp = temp->rlink;
        }
    }

    printf("\n");
}

/* Display backward */
void displayBackward(NODE head)
{
    NODE temp;

    printf("Backward: ");

    temp = head->llink;

    if (temp == head)
    {
        printf("List is empty");
    }
    else
    {
        while (temp != head)
        {
            printf("%d ", temp->data);
            temp = temp->llink;
        }
    }

    printf("\n");
}

/* Verify the links */
int verify(NODE head)
{
    NODE temp;

    temp = head;

    do
    {
        if (temp != temp->llink->rlink ||
            temp != temp->rlink->llink)
        {
            return 0;
        }

        temp = temp->rlink;

    } while (temp != head);

    return 1;
}

/* Search for a value */
NODE search(NODE head, int value)
{
    NODE temp = head->rlink;

    while (temp != head)
    {
        if (temp->data == value)
            return temp;

        temp = temp->rlink;
    }

    return NULL;
}

/* Delete all nodes */
void deleteAll(NODE head)
{
    NODE temp;

    while (head->rlink != head)
    {
        temp = head->rlink;
        ddelete(head, temp);
    }

    printf("All nodes deleted.\n");
}

int main()
{
    NODE head, temp, newnode;
    int choice, value, after;

    head = createHead();

    while (1)
    {
        printf("\n--- Circular Doubly Linked List ---\n");
        printf("1. Insert at end\n");
        printf("2. Insert after a given value\n");
        printf("3. Delete a given value\n");
        printf("4. Display forward\n");
        printf("5. Display backward\n");
        printf("6. Verify links\n");
        printf("7. Delete everything\n");
        printf("8. Try deleting head\n");
        printf("9. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);

                newnode = createNode(value);
                dinsert(head->llink, newnode);

                printf("Node inserted.\n");
                break;

            case 2:
                printf("Enter value after which to insert: ");
                scanf("%d", &after);

                temp = search(head, after);

                if (temp == NULL)
                {
                    printf("Value not found!\n");
                }
                else
                {
                    printf("Enter new value: ");
                    scanf("%d", &value);

                    newnode = createNode(value);
                    dinsert(temp, newnode);

                    printf("Node inserted.\n");
                }
                break;

            case 3:
                printf("Enter value to delete: ");
                scanf("%d", &value);

                temp = search(head, value);

                if (temp == NULL){
                    printf("Value not found!\n");
                }
                else
                {
                    ddelete(head, temp);
                }
                break;

            case 4:
                displayForward(head);
                break;

            case 5:
                displayBackward(head);
                break;

            case 6:
                if (verify(head))
                    printf("All links are correct.\n");
                else
                    printf("Link error detected!\n");
                break;

            case 7:
                deleteAll(head);
                break;

            case 8:
                ddelete(head, head);
                break;

            case 9:
                deleteAll(head);
                free(head);
                printf("Program terminated.\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
