/* B4. Threaded Binary Tree with a head node */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 200
#define LINE_LEN 2048

typedef struct ThreadedNode {
    int left_thread;                    /* 1 = left_child is a thread  */
    struct ThreadedNode *left_child;
    char data;
    struct ThreadedNode *right_child;
    int right_thread;                   /* 1 = right_child is a thread */
} ThreadedNode;

static ThreadedNode *head;

static ThreadedNode *new_node(char ch)
{
    ThreadedNode *p = malloc(sizeof *p);
    if (p == NULL)
        exit(EXIT_FAILURE);
    p->data = ch;
    p->left_child = p->right_child = NULL;
    p->left_thread = p->right_thread = 0;
    return p;
}

/* ordinary binary tree from level-order input, as in B1 */
static ThreadedNode *build_tree(char *line)
{
    ThreadedNode *queue[MAX], *root;
    int front = 0, rear = 0, side = 0;
    char *tok = strtok(line, " \t\r\n");

    if (tok == NULL || tok[0] == '#')
        return NULL;
    root = new_node(tok[0]);
    queue[rear++] = root;

    while (front < rear && (tok = strtok(NULL, " \t\r\n")) != NULL) {
        ThreadedNode *child = NULL;

        if (tok[0] != '#' && rear < MAX) {
            child = new_node(tok[0]);
            queue[rear++] = child;
        }
        if (side == 0)
            queue[front]->left_child = child;
        else
            queue[front++]->right_child = child;
        side = !side;
    }
    return root;
}

static int count_null_links(const ThreadedNode *p)
{
    int total = 0;

    if (p == NULL)
        return 0;
    total += p->left_child ? count_null_links(p->left_child) : 1;
    total += p->right_child ? count_null_links(p->right_child) : 1;
    return total;
}

/* stores the node pointers in inorder (used only while threading) */
static void collect(ThreadedNode *p, ThreadedNode *list[], int *n)
{
    if (p) {
        collect(p->left_child, list, n);
        list[(*n)++] = p;
        collect(p->right_child, list, n);
    }
}

/* attaches the head node and turns every NULL link into a thread */
static void make_threaded(ThreadedNode *root)
{
    ThreadedNode *list[MAX];
    int n = 0, i;

    head = new_node(' ');
    head->right_child = head;
    if (root == NULL) {
        head->left_child = head;
        head->left_thread = 1;
        return;
    }
    head->left_child = root;

    collect(root, list, &n);
    for (i = 0; i < n; i++) {
        if (list[i]->left_child == NULL) {      /* inorder predecessor */
            list[i]->left_child = i == 0 ? head : list[i - 1];
            list[i]->left_thread = 1;
        }
        if (list[i]->right_child == NULL) {     /* inorder successor */
            list[i]->right_child = i == n - 1 ? head : list[i + 1];
            list[i]->right_thread = 1;
        }
    }
}

/* inorder successor, without recursion or a stack */
static ThreadedNode *insucc(ThreadedNode *t)
{
    ThreadedNode *s = t->right_child;

    if (!t->right_thread)
        while (!s->left_thread)
            s = s->left_child;
    return s;
}

static void tinorder(void)
{
    ThreadedNode *t;

    printf("Threaded inorder: ");
    for (t = insucc(head); t != head; t = insucc(t))
        printf("%c ", t->data);
    printf("\n");
}

/* inserts child as the right child of parent */
static void insert_right(ThreadedNode *parent, ThreadedNode *child)
{
    child->right_child = parent->right_child;
    child->right_thread = parent->right_thread;
    child->left_child = parent;
    child->left_thread = 1;

    parent->right_child = child;
    parent->right_thread = 0;

    /* parent had a right subtree: its first node must now point to child */
    if (!child->right_thread)
        insucc(child)->left_child = child;
}

static void name_of(const ThreadedNode *p, char *out)
{
    if (p == head)
        strcpy(out, "head");
    else
        sprintf(out, "%c", p->data);
}

static void print_links(void)
{
    ThreadedNode *t;
    char left[8], right[8];
    int threads = 0;

    printf("\nNode | Left link       | Right link\n");
    printf("-----+-----------------+----------------\n");
    for (t = insucc(head); t != head; t = insucc(t)) {
        name_of(t->left_child, left);
        name_of(t->right_child, right);
        printf("  %c  | %-6s -> %-5s | %-6s -> %s\n", t->data,
               t->left_thread ? "thread" : "child", left,
               t->right_thread ? "thread" : "child", right);
        threads += t->left_thread + t->right_thread;
    }
    printf("Number of threads = %d\n", threads);
}

static ThreadedNode *find(char ch)
{
    ThreadedNode *t;

    for (t = insucc(head); t != head; t = insucc(t))
        if (t->data == ch)
            return t;
    return NULL;
}

static void free_all(void)
{
    ThreadedNode *list[MAX], *t;
    int n = 0, i;

    for (t = insucc(head); t != head; t = insucc(t))
        list[n++] = t;
    for (i = 0; i < n; i++)
        free(list[i]);
    free(head);
}

int main(void)
{
    char line[LINE_LEN];
    ThreadedNode *root;
    char p, c;
    int size = 0;
    ThreadedNode *t;

    printf("Level-order input (# = no child):\n");
    if (fgets(line, sizeof line, stdin) == NULL)
        return 0;

    root = build_tree(line);
    printf("NULL links in the ordinary tree = %d\n",
           root ? count_null_links(root) : 1);
    make_threaded(root);

    if (root == NULL) {
        printf("The tree is empty\n");
        free(head);
        return 0;
    }

    for (t = insucc(head); t != head; t = insucc(t))
        size++;

    print_links();
    tinorder();

    for (;;) {
        ThreadedNode *parent;

        printf("\nInsert right: enter parent and new letter (. . to stop): ");
        if (scanf(" %c %c", &p, &c) != 2 || p == '.')
            break;
        parent = find(p);
        if (parent == NULL) {
            printf("Parent %c is not in the tree\n", p);
        } else if (find(c) != NULL) {
            printf("%c is already in the tree\n", c);
        } else if (size == MAX) {
            printf("The tree is full\n");
        } else {
            insert_right(parent, new_node(c));
            size++;
            print_links();
            tinorder();
        }
    }

    free_all();
    return 0;
}
