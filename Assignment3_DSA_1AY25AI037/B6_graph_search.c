/* B6. DFS, BFS, connected components, spanning trees and
 *     articulation points on adjacency lists (undirected graph) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_V 50

typedef struct AdjNode {
    int vertex;
    struct AdjNode *next;
} AdjNode;

typedef struct {
    int from, to;
} Edge;

static AdjNode *adj[MAX_V];
static int n;
static int visited[MAX_V];
static Edge tree[MAX_V];                /* spanning tree edges */
static int tree_size;
static int dfn[MAX_V], low[MAX_V], is_art[MAX_V], counter;

/* sorted insert, so neighbours are taken in increasing order */
static void add_neighbour(int u, int v)
{
    AdjNode **link = &adj[u];
    AdjNode *node;

    while (*link != NULL && (*link)->vertex < v)
        link = &(*link)->next;
    if (*link != NULL && (*link)->vertex == v)
        return;                          /* duplicate edge */
    node = malloc(sizeof *node);
    if (node == NULL)
        exit(EXIT_FAILURE);
    node->vertex = v;
    node->next = *link;
    *link = node;
}

static void reset(void)
{
    memset(visited, 0, sizeof visited);
    tree_size = 0;
}

static void add_tree_edge(int u, int v)
{
    tree[tree_size].from = u;
    tree[tree_size].to = v;
    tree_size++;
}

static void dfs(int v)
{
    const AdjNode *p;

    visited[v] = 1;
    printf("%d ", v);
    for (p = adj[v]; p != NULL; p = p->next)
        if (!visited[p->vertex]) {
            add_tree_edge(v, p->vertex);
            dfs(p->vertex);
        }
}

static void bfs(int start)
{
    int queue[MAX_V];                    /* each vertex enters only once */
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;
    while (front < rear) {
        int v = queue[front++];
        const AdjNode *p;

        printf("%d ", v);
        for (p = adj[v]; p != NULL; p = p->next)
            if (!visited[p->vertex]) {
                visited[p->vertex] = 1;
                add_tree_edge(v, p->vertex);
                queue[rear++] = p->vertex;
            }
    }
}

static int connected(void)
{
    int v, components = 0;

    reset();
    printf("\nConnected components:\n");
    for (v = 0; v < n; v++)
        if (!visited[v]) {
            printf("  Component %d: ", ++components);
            dfs(v);
            printf("\n");
        }
    printf("Number of components = %d\n", components);
    return components;
}

/* runs search over the whole graph and prints the tree edges */
static void spanning_tree(const char *name, void (*search)(int), int components)
{
    int v, i;

    reset();
    printf("\n%s visiting order: ", name);
    for (v = 0; v < n; v++)
        if (!visited[v])
            search(v);

    printf("\n%s spanning %s edges: ", name,
           components == 1 ? "tree" : "forest");
    for (i = 0; i < tree_size; i++)
        printf("(%d,%d) ", tree[i].from, tree[i].to);

    if (components == 1)
        printf("\nEdge count = %d, n - 1 = %d -> %s\n", tree_size, n - 1,
               tree_size == n - 1 ? "verified" : "FAILED");
    else
        printf("\nEdge count = %d, n - components = %d -> %s\n",
               tree_size, n - components,
               tree_size == n - components ? "verified" : "FAILED");
}

/* parent is -1 for the root of a DFS tree */
static void dfnlow(int u, int parent)
{
    const AdjNode *p;
    int children = 0;

    dfn[u] = low[u] = ++counter;
    for (p = adj[u]; p != NULL; p = p->next) {
        int w = p->vertex;

        if (dfn[w] == 0) {                       /* tree edge */
            children++;
            dfnlow(w, u);
            if (low[w] < low[u])
                low[u] = low[w];
            if (parent != -1 && low[w] >= dfn[u])
                is_art[u] = 1;
        } else if (w != parent && dfn[w] < low[u]) {
            low[u] = dfn[w];                     /* back edge */
        }
    }
    if (parent == -1 && children > 1)
        is_art[u] = 1;
}

static void print_row(const char *label, const int *a)
{
    int i;

    printf("%-7s", label);
    for (i = 0; i < n; i++)
        printf("%4d", a[i]);
    printf("\n");
}

static void articulation_points(void)
{
    int v, found = 0, vertex[MAX_V];

    for (v = 0; v < n; v++) {
        vertex[v] = v;
        if (dfn[v] == 0)
            dfnlow(v, -1);
    }
    printf("\n");
    print_row("vertex", vertex);
    print_row("dfn", dfn);
    print_row("low", low);

    printf("Articulation points: ");
    for (v = 0; v < n; v++)
        if (is_art[v]) {
            printf("%d ", v);
            found = 1;
        }
    printf("%s\n", found ? "" : "none");
}

static void free_lists(void)
{
    int v;

    for (v = 0; v < n; v++)
        while (adj[v] != NULL) {
            AdjNode *old = adj[v];
            adj[v] = old->next;
            free(old);
        }
}

int main(void)
{
    int e, i, u, v, components;

    printf("Enter n and e: ");
    if (scanf("%d %d", &n, &e) != 2 || n < 1 || n > MAX_V || e < 0) {
        printf("Invalid input (n must be 1 to %d)\n", MAX_V);
        return 1;
    }
    printf("Enter %d edges (u v), one per line:\n", e);
    for (i = 0; i < e; i++) {
        if (scanf("%d %d", &u, &v) != 2) {
            printf("Invalid edge\n");
            break;
        }
        if (u < 0 || u >= n || v < 0 || v >= n || u == v) {
            printf("Edge (%d,%d) ignored\n", u, v);
            continue;
        }
        add_neighbour(u, v);
        add_neighbour(v, u);
    }

    components = connected();
    spanning_tree("DFS", dfs, components);
    spanning_tree("BFS", bfs, components);
    articulation_points();

    free_lists();
    return 0;
}
