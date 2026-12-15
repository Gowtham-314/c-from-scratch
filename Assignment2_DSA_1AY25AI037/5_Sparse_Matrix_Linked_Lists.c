/*
    B5. Sparse Matrix with Linked Lists

    Using the textbook's representation:
    • Create a head node for each row and column, and an entry node for each nonzero
    term.
    • Use circular row and column lists, and a tag field with a union.
    The program should:

    1. Read rows cols terms, followed by the triples in row-major order.
    2. Build the structure with an hdnode[] array.
    3. Print the matrix row by row by walking the row lists, printing the zeros too.
    4. Print the number of nodes you allocated and check that it equals max(rows, cols) +
    terms + 1.
    5. Print, for each column, the sum of its entries by walking the column lists.
    
 */


#include <stdio.h>
#include <stdlib.h>

#define HEAD 0
#define ENTRY 1

typedef struct matrixnode *matrixpointer;

struct matrixnode
{
    matrixpointer right;
    matrixpointer down;
    int tag;

    union
    {
        matrixpointer next;

        struct
        {
            int row;
            int col;
            int value;
        } entry;
    } u;
};

int nodeCount = 0;

/* Create a new node */
matrixpointer createNode()
{
    matrixpointer temp;

    temp = (matrixpointer)malloc(sizeof(struct matrixnode));

    if (temp == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    nodeCount++;
    return temp;
}

/* Display the matrix row by row */
void displayMatrix(matrixpointer hdnode[], int rows, int cols)
{
    int i, j;
    matrixpointer temp;

    printf("\nSparse Matrix:\n");

    for (i = 0; i < rows; i++)
    {
        temp = hdnode[i]->right;

        for (j = 0; j < cols; j++)
        {
            if (temp != hdnode[i] &&
                temp->u.entry.col == j)
            {
                printf("%5d", temp->u.entry.value);
                temp = temp->right;
            }
            else
            {
                printf("%5d", 0);
            }
        }

        printf("\n");
    }
}

/* Find sum of every column */
void columnSum(matrixpointer hdnode[], int rows, int cols)
{
    int i, sum;
    matrixpointer temp;

    printf("\nColumn Sums:\n");

    for (i = 0; i < cols; i++)
    {
        sum = 0;
        temp = hdnode[i]->down;

        while (temp != hdnode[i])
        {
            sum = sum + temp->u.entry.value;
            temp = temp->down;
        }

        printf("Column %d = %d\n", i, sum);
    }
}

/* Free all allocated nodes */
void freeMatrix(matrixpointer hdnode[], int max)
{
    int i;
    matrixpointer temp, next;

    /* Free entry nodes using row lists */
    for (i = 0; i < max; i++)
    {
        temp = hdnode[i]->right;

        while (temp != hdnode[i])
        {
            next = temp->right;
            free(temp);
            temp = next;
        }
    }

    /* Free head nodes */
    for (i = 0; i < max; i++)
    {
        free(hdnode[i]);
    }

    /* Free master node */
    free(hdnode[max]);

    free(hdnode);
}

int main()
{
    int rows, cols, terms;
    int i, r, c, value;
    int max;

    matrixpointer *hdnode;
    matrixpointer *lastRow;
    matrixpointer *lastCol;
    matrixpointer temp;

    printf("Enter number of rows, columns and terms: ");
    scanf("%d %d %d", &rows, &cols, &terms);

    if (rows <= 0 || cols <= 0 || terms < 0 ||
        terms > rows * cols)
    {
        printf("Invalid matrix size or number of terms.\n");
        return 1;
    }

    max = (rows > cols) ? rows : cols;

    /* Allocate head node array */
    hdnode = (matrixpointer *)malloc(
        (max + 1) * sizeof(matrixpointer));

    lastRow = (matrixpointer *)malloc(
        max * sizeof(matrixpointer));

    lastCol = (matrixpointer *)malloc(
        max * sizeof(matrixpointer));

    if (hdnode == NULL || lastRow == NULL || lastCol == NULL)
    {
        printf("Memory allocation failed!\n");
        return 1;
    }

    /* Create head nodes */
    for (i = 0; i < max; i++)
    {
        hdnode[i] = createNode();

        hdnode[i]->tag = HEAD;
        hdnode[i]->right = hdnode[i];
        hdnode[i]->down = hdnode[i];

        hdnode[i]->u.next = NULL;

        lastRow[i] = hdnode[i];
        lastCol[i] = hdnode[i];
    }

    /* Create master node */
    hdnode[max] = createNode();
    hdnode[max]->tag = HEAD;

    if (max == 0)
    {
        hdnode[max]->u.next = hdnode[max];
    }
    else
    {
        hdnode[max]->u.next = hdnode[0];

        for (i = 0; i < max - 1; i++)
        {
            hdnode[i]->u.next = hdnode[i + 1];
        }

        hdnode[max - 1]->u.next = hdnode[max];
    }

    /* Read and create entry nodes */
    printf("\nEnter the non-zero terms (row column value):\n");

    for (i = 0; i < terms; i++)
    {
        scanf("%d %d %d", &r, &c, &value);

        if (r < 0 || r >= rows ||
            c < 0 || c >= cols || value == 0)
        {
            printf("Invalid entry!\n");
            free(lastRow);
            free(lastCol);
            freeMatrix(hdnode, max);
            return 1;
        }

        temp = createNode();

        temp->tag = ENTRY;
        temp->u.entry.row = r;
        temp->u.entry.col = c;
        temp->u.entry.value = value;

        /* Insert into row circular list */
        temp->right = hdnode[r];
        lastRow[r]->right = temp;
        lastRow[r] = temp;

        /* Insert into column circular list */
        temp->down = hdnode[c];
        lastCol[c]->down = temp;
        lastCol[c] = temp;
    }

    /* Display matrix */
    displayMatrix(hdnode, rows, cols);

    /* Display allocated node count */
    printf("\nAllocated Nodes = %d\n", nodeCount);

    printf("Expected Nodes = %d\n", max + terms + 1);

    if (nodeCount == max + terms + 1)
        printf("Node count is correct.\n");
    else
        printf("Node count is incorrect.\n");

    /* Display column sums */
    columnSum(hdnode, rows, cols);

    free(lastRow);
    free(lastCol);

    freeMatrix(hdnode, max);

    return 0;
}

