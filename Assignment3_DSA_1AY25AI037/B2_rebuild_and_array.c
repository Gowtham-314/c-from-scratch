/* B2. Rebuild from preorder + inorder, then convert to array form */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define MAX_HEIGHT 16                  /* array needs 2^height cells */
#define BLANK '-'

typedef struct Node {
    char data;
    struct Node *left, *right;
} Node;

static void free_tree(Node *p)
{
    if (p) {
        free_tree(p->left);
        free_tree(p->right);
        free(p);
    }
}

/* Every character must occur exactly once in each sequence. */
static int check_input(const char *pre, const char *in)
{
    size_t i, n = strlen(pre);

    if (n != strlen(in)) {
        printf("Error: the sequences have different lengths\n");
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (strchr(pre + i + 1, pre[i])) {
            printf("Error: '%c' is repeated in preorder\n", pre[i]);
            return 0;
        }
        if (strchr(in + i + 1, in[i])) {
            printf("Error: '%c' is repeated in inorder\n", in[i]);
            return 0;
        }
        if (!strchr(in, pre[i])) {
            printf("Error: '%c' is in preorder but not in inorder\n", pre[i]);
            return 0;
        }
    }
    return 1;
}

/* Builds a tree of len nodes from pre[0..len-1] and in[0..len-1].
 * Clears *ok when no tree can produce the two sequences. */
static Node *build(const char *pre, const char *in, int len, int *ok)
{
    const char *pos;
    Node *root;
    int left_size;

    if (len == 0 || !*ok)
        return NULL;

    pos = memchr(in, pre[0], (size_t)len);    /* root inside inorder */
    if (pos == NULL) {
        *ok = 0;
        return NULL;
    }
    left_size = (int)(pos - in);

    root = malloc(sizeof *root);
    if (root == NULL)
        exit(EXIT_FAILURE);
    root->data = pre[0];
    root->left = build(pre + 1, in, left_size, ok);
    root->right = build(pre + 1 + left_size, pos + 1, len - left_size - 1, ok);
    return root;
}

/* each traversal appends to out[] and advances *k */
static void preorder(const Node *p, char *out, int *k)
{
    if (p) {
        out[(*k)++] = p->data;
        preorder(p->left, out, k);
        preorder(p->right, out, k);
    }
}

static void inorder(const Node *p, char *out, int *k)
{
    if (p) {
        inorder(p->left, out, k);
        out[(*k)++] = p->data;
        inorder(p->right, out, k);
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

static int height(const Node *p)
{
    int l, r;

    if (p == NULL)
        return 0;
    l = height(p->left);
    r = height(p->right);
    return 1 + (l > r ? l : r);
}

static void to_array(const Node *p, char *a, int i)
{
    if (p) {
        a[i] = p->data;
        to_array(p->left, a, 2 * i);
        to_array(p->right, a, 2 * i + 1);
    }
}

/* finds, by following pointers only, the node holding ch */
static Node *find(Node *p, char ch)
{
    Node *q;

    if (p == NULL || p->data == ch)
        return p;
    q = find(p->left, ch);
    return q ? q : find(p->right, ch);
}

static Node *find_parent(Node *p, const Node *child)
{
    Node *q;

    if (p == NULL)
        return NULL;
    if (p->left == child || p->right == child)
        return p;
    q = find_parent(p->left, child);
    return q ? q : find_parent(p->right, child);
}

/* prints one relative: value by formula versus value by pointer */
static void compare(const char *label, const char *a, int size,
                    int j, const Node *by_pointer)
{
    char by_formula = (j >= 1 && j <= size) ? a[j] : BLANK;
    char pointer_value = by_pointer ? by_pointer->data : BLANK;

    printf("  %-12s index %3d : array = %c, pointer = %c  [%s]\n",
           label, j, by_formula, pointer_value,
           by_formula == pointer_value ? "match" : "MISMATCH");
}

int main(void)
{
    char pre[MAX_LEN], in[MAX_LEN];
    char new_pre[MAX_LEN] = "", new_in[MAX_LEN] = "";
    char *array;
    Node *root;
    int n, h, size, i, k, ok = 1;

    printf("Preorder sequence (no spaces): ");
    if (scanf("%99s", pre) != 1)
        return 0;
    printf("Inorder sequence  (no spaces): ");
    if (scanf("%99s", in) != 1)
        return 0;

    if (!check_input(pre, in))
        return 0;

    n = (int)strlen(pre);
    root = build(pre, in, n, &ok);
    if (!ok) {
        printf("Error: inconsistent input, no binary tree has both sequences\n");
        free_tree(root);
        return 0;
    }

    printf("\nPostorder: ");
    postorder(root);

    k = 0;
    preorder(root, new_pre, &k);
    new_pre[k] = '\0';
    k = 0;
    inorder(root, new_in, &k);
    new_in[k] = '\0';
    printf("\nRegenerated preorder: %s (%s)\n", new_pre,
           strcmp(pre, new_pre) == 0 ? "verified" : "differs");
    printf("Regenerated inorder : %s (%s)\n", new_in,
           strcmp(in, new_in) == 0 ? "verified" : "differs");

    h = height(root);
    if (h > MAX_HEIGHT) {
        printf("Height %d is too large for the array form\n", h);
        free_tree(root);
        return 0;
    }

    size = (1 << h) - 1;
    array = malloc((size_t)size + 1);          /* index 0 is not used */
    if (array == NULL) {
        free_tree(root);
        return 1;
    }
    memset(array, BLANK, (size_t)size + 1);
    to_array(root, array, 1);

    printf("\nArray representation (%c = blank):\nIndex:", BLANK);
    for (i = 1; i <= size; i++)
        printf("%4d", i);
    printf("\nValue:");
    for (i = 1; i <= size; i++)
        printf("%4c", array[i]);
    printf("\nHeight = %d, cells = %d, used = %d, wasted = %d\n",
           h, size, n, size - n);

    for (;;) {
        Node *node;

        printf("\nEnter index (0 to stop): ");
        if (scanf("%d", &i) != 1 || i == 0)
            break;
        if (i < 1 || i > size || array[i] == BLANK) {
            printf("There is no node at index %d\n", i);
            continue;
        }

        node = find(root, array[i]);
        printf("Node %c\n", array[i]);
        if (i == 1)
            printf("  It is the root, so it has no parent\n");
        else
            compare("Parent", array, size, i / 2, find_parent(root, node));
        compare("Left child", array, size, 2 * i, node->left);
        compare("Right child", array, size, 2 * i + 1, node->right);
    }

    free(array);
    free_tree(root);
    return 0;
}
