
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 200            /* largest number of nodes */
#define LINE_LEN 2048

typedef struct Node {
    char data;
    struct Node *left, *right;
} Node;

/* ---------- construction ---------- */

static Node *new_node(char ch)
{
    Node *p = malloc(sizeof *p);
    if (p == NULL) {
        printf("Out of memory\n");
        exit(EXIT_FAILURE);
    }
    p->data = ch;
    p->left = p->right = NULL;
    return p;
}

static void free_tree(Node *root)
{
    if (root == NULL)
        return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

/* Builds the tree using a queue. Sets *ok to 0 if the input is wrong. */
static Node *build_tree(char *line, int *ok)
{
    Node *queue[MAX];
    Node *root = NULL;
    int front = 0, rear = 0;
    int side = 0;                        /* 0 = left child, 1 = right child */
    char *tok = strtok(line, " \t\r\n");

    *ok = 1;
    if (tok == NULL)
        return NULL;
    if (strlen(tok) != 1) {
        *ok = 0;
        return NULL;
    }
    if (tok[0] != '#') {
        root = new_node(tok[0]);
        queue[rear++] = root;
    }

    while ((tok = strtok(NULL, " \t\r\n")) != NULL) {
        Node *child = NULL;

        /* a symbol with no waiting parent, or a long symbol, is an error */
        if (strlen(tok) != 1 || front == rear) {
            *ok = 0;
            break;
        }
        if (tok[0] != '#') {
            if (rear == MAX) {
                *ok = 0;
                break;
            }
            child = new_node(tok[0]);
            queue[rear++] = child;
        }
        if (side == 0) {
            queue[front]->left = child;
        } else {
            queue[front]->right = child;
            front++;                     /* this parent is finished */
        }
        side = 1 - side;
    }

    if (!*ok) {
        free_tree(root);
        return NULL;
    }
    return root;
}

/* ---------- traversals ---------- */

static void preorder(const Node *p)
{
    if (p) {
        printf("%c ", p->data);
        preorder(p->left);
        preorder(p->right);
    }
}

static void inorder(const Node *p)
{
    if (p) {
        inorder(p->left);
        printf("%c ", p->data);
        inorder(p->right);
    }
}

static void postorder(const Node *p)
{
    if (p) {
        postorder(p->left);
        postorder(p->right);
        printf("%c ", p->data);
    }
}

/* inorder with our own stack of node pointers */
static void iterative_inorder(Node *p)
{
    Node *stack[MAX];
    int top = 0;

    while (p != NULL || top > 0) {
        if (p != NULL) {                 /* go left, remembering the path */
            stack[top++] = p;
            p = p->left;
        } else {                         /* visit, then turn right */
            p = stack[--top];
            printf("%c ", p->data);
            p = p->right;
        }
    }
}

static void level_order(Node *root)
{
    Node *queue[MAX];
    int front = 0, rear = 0;

    if (root != NULL)
        queue[rear++] = root;
    while (front < rear) {
        Node *p = queue[front++];
        printf("%c ", p->data);
        if (p->left)
            queue[rear++] = p->left;
        if (p->right)
            queue[rear++] = p->right;
    }
}

/* ---------- counting ---------- */

static int count_nodes(const Node *p)
{
    if (p == NULL)
        return 0;
    return 1 + count_nodes(p->left) + count_nodes(p->right);
}

static int count_leaves(const Node *p)
{
    if (p == NULL)
        return 0;
    if (p->left == NULL && p->right == NULL)
        return 1;
    return count_leaves(p->left) + count_leaves(p->right);
}

static int count_degree_two(const Node *p)
{
    int here;

    if (p == NULL)
        return 0;
    here = (p->left != NULL && p->right != NULL) ? 1 : 0;
    return here + count_degree_two(p->left) + count_degree_two(p->right);
}

/* a single node has height 1, an empty tree has height 0 */
static int height(const Node *p)
{
    int hl, hr;

    if (p == NULL)
        return 0;
    hl = height(p->left);
    hr = height(p->right);
    return (hl > hr ? hl : hr) + 1;
}

static void report(Node *root)
{
    int n = count_nodes(root);
    int n0 = count_leaves(root);
    int n2 = count_degree_two(root);
    int k = height(root);

    if (root == NULL)
        printf("\nThe tree is empty.\n");

    printf("\nPreorder           : "); preorder(root);
    printf("\nInorder            : "); inorder(root);
    printf("\nIterative inorder  : "); iterative_inorder(root);
    printf("\nPostorder          : "); postorder(root);
    printf("\nLevel order        : "); level_order(root);

    printf("\n\nNodes = %d, Leaves (n0) = %d, Degree-2 (n2) = %d, Height = %d\n",
           n, n0, n2, k);

    if (root == NULL)
        printf("n0 = n2 + 1 applies only to a non-empty tree\n");
    else
        printf("Check n0 = n2 + 1 : %d = %d + 1 -> %s\n",
               n0, n2, n0 == n2 + 1 ? "verified" : "FAILED");

    if (k < 63) {
        unsigned long long max_nodes = (1ULL << k) - 1;
        printf("Maximum nodes for depth %d (2^k - 1) = %llu\n", k, max_nodes);
        printf("Full binary tree  : %s\n",
               root == NULL ? "Yes (trivially, no nodes)"
               : (unsigned long long)n == max_nodes ? "Yes" : "No");
    } else {
        printf("Maximum nodes for depth %d = 2^%d - 1\n", k, k);
        printf("Full binary tree  : No\n");
    }
}

int main(void)
{
    char line[LINE_LEN];

    for (;;) {
        Node *root;
        int ok;

        printf("\nLevel-order input (# = no child, empty line to stop):\n");
        if (fgets(line, sizeof line, stdin) == NULL || line[0] == '\n')
            break;

        root = build_tree(line, &ok);
        if (!ok) {
            printf("Invalid input: use single letters or #, separated by spaces.\n");
            continue;
        }
        report(root);
        free_tree(root);
    }
    return 0;
}
