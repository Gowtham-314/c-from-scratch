/* B5. Graph representations (matrix + lists) and ADT operations */
#include <stdio.h>
#include <stdlib.h>

#define MAX_V 50

typedef struct AdjNode {
    int vertex;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    int n;                              /* number of vertices */
    int e;                              /* number of edges    */
    int directed;
    int matrix[MAX_V][MAX_V];
    AdjNode *list[MAX_V];
} Graph;

static int valid_vertex(const Graph *g, int v)
{
    return v >= 0 && v < g->n;
}

/* adds v to the list of u, keeping the list in increasing order */
static void list_add(Graph *g, int u, int v)
{
    AdjNode **link = &g->list[u];
    AdjNode *node = malloc(sizeof *node);

    if (node == NULL)
        exit(EXIT_FAILURE);
    while (*link != NULL && (*link)->vertex < v)
        link = &(*link)->next;
    node->vertex = v;
    node->next = *link;
    *link = node;
}

static void list_remove(Graph *g, int u, int v)
{
    AdjNode **link = &g->list[u];

    while (*link != NULL && (*link)->vertex != v)
        link = &(*link)->next;
    if (*link != NULL) {
        AdjNode *old = *link;
        *link = old->next;
        free(old);
    }
}

/* returns 1 if the edge was added */
static int InsertEdge(Graph *g, int u, int v)
{
    if (!valid_vertex(g, u) || !valid_vertex(g, v)) {
        printf("Edge (%d,%d) rejected: vertex out of range\n", u, v);
        return 0;
    }
    if (u == v) {
        printf("Edge (%d,%d) rejected: self-loop\n", u, v);
        return 0;
    }
    if (g->matrix[u][v]) {
        printf("Edge (%d,%d) rejected: duplicate\n", u, v);
        return 0;
    }
    g->matrix[u][v] = 1;
    list_add(g, u, v);
    if (!g->directed) {
        g->matrix[v][u] = 1;
        list_add(g, v, u);
    }
    g->e++;
    return 1;
}

static int DeleteEdge(Graph *g, int u, int v)
{
    if (!valid_vertex(g, u) || !valid_vertex(g, v) || !g->matrix[u][v]) {
        printf("Edge (%d,%d) does not exist\n", u, v);
        return 0;
    }
    g->matrix[u][v] = 0;
    list_remove(g, u, v);
    if (!g->directed) {
        g->matrix[v][u] = 0;
        list_remove(g, v, u);
    }
    g->e--;
    return 1;
}

static void Adjacent(const Graph *g, int v)
{
    const AdjNode *p;

    if (!valid_vertex(g, v)) {
        printf("Vertex %d does not exist\n", v);
        return;
    }
    printf("Vertices adjacent to %d:", v);
    for (p = g->list[v]; p != NULL; p = p->next)
        printf(" %d", p->vertex);
    printf(g->list[v] ? "\n" : " none\n");
}

/* a graph with no edges is treated as empty */
static int IsEmpty(const Graph *g)
{
    return g->e == 0;
}

static void print_matrix(const Graph *g)
{
    int i, j;

    printf("\nAdjacency matrix:\n    ");
    for (j = 0; j < g->n; j++)
        printf("%3d", j);
    printf("\n");
    for (i = 0; i < g->n; i++) {
        printf("%3d:", i);
        for (j = 0; j < g->n; j++)
            printf("%3d", g->matrix[i][j]);
        printf("\n");
    }
}

static void print_lists(const Graph *g)
{
    int i;
    const AdjNode *p;

    printf("\nAdjacency lists:\n");
    for (i = 0; i < g->n; i++) {
        printf("%3d:", i);
        for (p = g->list[i]; p != NULL; p = p->next)
            printf(" -> %d", p->vertex);
        printf(" -> NULL\n");
    }
}

static void print_degrees(const Graph *g)
{
    int out[MAX_V] = {0}, in[MAX_V] = {0};
    int i, sum = 0;
    const AdjNode *p;

    for (i = 0; i < g->n; i++)
        for (p = g->list[i]; p != NULL; p = p->next) {
            out[i]++;
            in[p->vertex]++;
        }

    printf("\n");
    for (i = 0; i < g->n; i++) {
        if (g->directed) {
            printf("Vertex %d: in-degree = %d, out-degree = %d\n",
                   i, in[i], out[i]);
            sum += in[i] + out[i];
        } else {
            printf("Vertex %d: degree = %d\n", i, out[i]);
            sum += out[i];
        }
    }
    printf("Sum of degrees = %d, sum/2 = %d, e = %d -> %s\n",
           sum, sum / 2, g->e, sum / 2 == g->e ? "verified" : "FAILED");
}

static void print_memory(const Graph *g)
{
    int cells = g->n * g->n;
    int nodes = g->directed ? g->e : 2 * g->e;
    size_t matrix_bytes = (size_t)cells * sizeof(int);
    size_t list_bytes = (size_t)g->n * sizeof(AdjNode *)
                      + (size_t)nodes * sizeof(AdjNode);

    printf("\nMatrix: n*n = %d cells (%zu bytes)\n", cells, matrix_bytes);
    printf("Lists : n + %s = %d + %d = %d (heads + list nodes, %zu bytes)\n",
           g->directed ? "e" : "2e", g->n, nodes, g->n + nodes, list_bytes);
    printf("For a sparse graph (e much smaller than n*n) adjacency lists are "
           "better.\n");
    if (g->n + nodes < cells)
        printf("This graph: the lists use fewer cells than the matrix.\n");
    else
        printf("This graph is dense: the lists do not save any cells.\n");
}

static void print_graph(const Graph *g)
{
    if (IsEmpty(g))
        printf("\nThe graph has no edges\n");
    print_matrix(g);
    print_lists(g);
    print_degrees(g);
    print_memory(g);
}

static void free_graph(Graph *g)
{
    int i;

    for (i = 0; i < g->n; i++)
        while (g->list[i] != NULL) {
            AdjNode *old = g->list[i];
            g->list[i] = old->next;
            free(old);
        }
}

int main(void)
{
    static Graph g;                     /* static: starts filled with zeros */
    static int edges[MAX_V * MAX_V][2];
    int n, m, i, choice, u, v;

    printf("Enter n and e: ");
    if (scanf("%d %d", &n, &m) != 2 || n < 1 || n > MAX_V
        || m < 0 || m > MAX_V * MAX_V) {
        printf("Invalid input (n must be 1 to %d)\n", MAX_V);
        return 1;
    }
    printf("Enter %d edges (u v), one per line:\n", m);
    for (i = 0; i < m; i++)
        if (scanf("%d %d", &edges[i][0], &edges[i][1]) != 2) {
            printf("Invalid edge\n");
            return 1;
        }
    printf("Type 0 for undirected or 1 for directed: ");
    if (scanf("%d", &g.directed) != 1 || (g.directed != 0 && g.directed != 1)) {
        printf("Invalid flag\n");
        return 1;
    }

    g.n = n;
    for (i = 0; i < m; i++)
        InsertEdge(&g, edges[i][0], edges[i][1]);
    print_graph(&g);

    for (;;) {
        printf("\n1.InsertEdge  2.DeleteEdge  3.Adjacent  4.IsEmpty  "
               "5.Print  0.Exit\nChoice: ");
        if (scanf("%d", &choice) != 1 || choice == 0)
            break;
        switch (choice) {
        case 1:
        case 2:
            printf("u v: ");
            if (scanf("%d %d", &u, &v) != 2)
                break;
            if (choice == 1 && InsertEdge(&g, u, v))
                printf("Edge (%d,%d) inserted\n", u, v);
            else if (choice == 2 && DeleteEdge(&g, u, v))
                printf("Edge (%d,%d) deleted\n", u, v);
            break;
        case 3:
            printf("v: ");
            if (scanf("%d", &v) == 1)
                Adjacent(&g, v);
            break;
        case 4:
            printf("IsEmpty: %s\n", IsEmpty(&g) ? "true" : "false");
            break;
        case 5:
            print_graph(&g);
            break;
        default:
            printf("Invalid choice\n");
        }
    }

    free_graph(&g);
    return 0;
}
