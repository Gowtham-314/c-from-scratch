/* B5: Sparse matrix using circular row and column linked lists.
   Head nodes are created for max(rows, cols), plus one master head node. */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node Node;
struct Node {
    int tag;
    union {
        struct { int rows, cols, terms; Node *right, *down, *next; } head;
        struct { int row, col, value; Node *right, *down; } entry;
    } u;
};

Node *makeHead(void) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (!p) { printf("Memory allocation failed.\n"); exit(1); }
    p->tag = 1; p->u.head.right = p; p->u.head.down = p; p->u.head.next = p;
    return p;
}
Node *makeEntry(int r, int c, int value) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (!p) { printf("Memory allocation failed.\n"); exit(1); }
    p->tag = 0; p->u.entry.row = r; p->u.entry.col = c; p->u.entry.value = value;
    p->u.entry.right = p; p->u.entry.down = p; return p;
}
int main(void) {
    int rows, cols, terms, i, r, c, value, max, allocated = 0;
    Node **hdnode, *master;
    printf("Enter rows, columns and nonzero terms: ");
    scanf("%d%d%d", &rows, &cols, &terms);
    if (rows <= 0 || cols <= 0 || terms < 0 || terms > rows * cols) {
        printf("Invalid dimensions or term count.\n"); return 0;
    }
    max = (rows > cols) ? rows : cols;
    hdnode = (Node **)malloc((max + 1) * sizeof(Node *));
    master = makeHead(); allocated++;
    master->u.head.rows = rows; master->u.head.cols = cols; master->u.head.terms = terms;
    hdnode[0] = master;
    for (i = 1; i <= max; i++) { hdnode[i] = makeHead(); allocated++; }
    if (max == 0) master->u.head.next = master;
    else master->u.head.next = hdnode[1];
    hdnode[max]->u.head.next = master;

    for (i = 0; i < terms; i++) {
        Node *p, *last;
        printf("Enter row column value (0-based): ");
        scanf("%d%d%d", &r, &c, &value);
        if (r < 0 || r >= rows || c < 0 || c >= cols || value == 0) {
            printf("Invalid nonzero term. Try again.\n"); i--; continue;
        }
        p = makeEntry(r, c, value); allocated++;
        /* Insert at the end of the row's circular list. */
        last = hdnode[r + 1];
        while (last->u.head.right != hdnode[r + 1]) last = last->u.entry.right;
        last->u.entry.right = p; p->u.entry.right = hdnode[r + 1];
        /* Insert at the end of the column's circular list. */
        last = hdnode[c + 1];
        while (last->u.head.down != hdnode[c + 1]) last = last->u.entry.down;
        last->u.entry.down = p; p->u.entry.down = hdnode[c + 1];
    }

    printf("\nMatrix:\n");
    for (r = 0; r < rows; r++) {
        Node *p = hdnode[r + 1]->u.head.right;
        for (c = 0; c < cols; c++) {
            if (p != hdnode[r + 1] && p->u.entry.col == c) {
                printf("%5d", p->u.entry.value); p = p->u.entry.right;
            } else printf("%5d", 0);
        }
        printf("\n");
    }
    printf("\nAllocated nodes = %d\nExpected nodes = %d\n",
           allocated, (rows > cols ? rows : cols) + terms + 1);
    if (allocated == max + terms + 1) printf("Node count is correct.\n");
    else printf("Node count does not match.\n");

    printf("\nColumn sums:\n");
    for (c = 0; c < cols; c++) {
        int sum = 0; Node *p = hdnode[c + 1]->u.head.down;
        while (p != hdnode[c + 1]) { sum += p->u.entry.value; p = p->u.entry.down; }
        printf("Column %d sum = %d\n", c, sum);
    }
    /* Free entry nodes by traversing row lists, then free all head nodes. */
    for (r = 0; r < rows; r++) {
        Node *p = hdnode[r + 1]->u.head.right;
        while (p != hdnode[r + 1]) { Node *temp = p; p = p->u.entry.right; free(temp); }
    }
    for (i = 0; i <= max; i++) free(hdnode[i]);
    free(hdnode);
    return 0;
}
