/* B3. BST Dictionary (menu driven, no duplicate keys) */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

/* Returns NULL if the tree is empty or key is already present.
 * Otherwise returns the last node visited, which will be the parent. */
static Node *modified_search(Node *t, int key)
{
    while (t != NULL) {
        Node *next;

        if (key == t->key)
            return NULL;
        next = key < t->key ? t->left : t->right;
        if (next == NULL)
            return t;
        t = next;
    }
    return NULL;
}

static void insert(Node **root, int key)
{
    Node *parent = modified_search(*root, key);
    Node *fresh;

    if (parent == NULL && *root != NULL) {
        printf("Duplicate key %d rejected\n", key);
        return;
    }
    fresh = malloc(sizeof *fresh);
    if (fresh == NULL) {
        printf("Out of memory\n");
        exit(EXIT_FAILURE);
    }
    fresh->key = key;
    fresh->left = fresh->right = NULL;

    if (*root == NULL)
        *root = fresh;
    else if (key < parent->key)
        parent->left = fresh;
    else
        parent->right = fresh;
}

static Node *search_recursive(Node *t, int key)
{
    if (t == NULL || t->key == key)
        return t;
    if (key < t->key)
        return search_recursive(t->left, key);
    return search_recursive(t->right, key);
}

static Node *search_iterative(Node *t, int key)
{
    while (t != NULL && t->key != key)
        t = key < t->key ? t->left : t->right;
    return t;
}

/* puts child in the place that node occupies under parent */
static void replace_child(Node **root, Node *parent, Node *node, Node *child)
{
    if (parent == NULL)
        *root = child;
    else if (parent->left == node)
        parent->left = child;
    else
        parent->right = child;
}

static void delete_key(Node **root, int key)
{
    Node *t = *root, *parent = NULL;

    while (t != NULL && t->key != key) {
        parent = t;
        t = key < t->key ? t->left : t->right;
    }
    if (t == NULL) {
        printf("Key %d not found\n", key);
        return;
    }

    if (t->left != NULL && t->right != NULL) {
        /* two children: copy the largest key of the left subtree */
        Node *big = t->left, *big_parent = t;

        while (big->right != NULL) {
            big_parent = big;
            big = big->right;
        }
        printf("Case 3 (two children): %d is replaced by %d\n", key, big->key);
        t->key = big->key;
        replace_child(root, big_parent, big, big->left);
        free(big);
    } else {
        Node *child = t->left != NULL ? t->left : t->right;

        if (child == NULL)
            printf("Case 1 (leaf): %d removed\n", key);
        else
            printf("Case 2 (one child): %d replaced by its child %d\n",
                   key, child->key);
        replace_child(root, parent, t, child);
        free(t);
    }
}

static void inorder(const Node *t)
{
    if (t) {
        inorder(t->left);
        printf("%d ", t->key);
        inorder(t->right);
    }
}

/* Draws the tree turned 90 degrees: root on the left, right subtree above.
 * L and R show which child of its parent a node is. */
static void show_shape(const Node *t, int depth, char tag)
{
    if (t == NULL)
        return;
    show_shape(t->right, depth + 1, 'R');
    printf("%*s%c:%d\n", depth * 6, "", tag, t->key);
    show_shape(t->left, depth + 1, 'L');
}

static void display(const Node *root)
{
    if (root == NULL) {
        printf("Tree is empty\n");
        return;
    }
    printf("Inorder: ");
    inorder(root);
    printf("\nTree shape (T = root, L = left child, R = right child):\n");
    show_shape(root, 0, 'T');
}

static int minimum(const Node *t)
{
    while (t->left)
        t = t->left;
    return t->key;
}

static int maximum(const Node *t)
{
    while (t->right)
        t = t->right;
    return t->key;
}

static int height(const Node *t)
{
    int l, r;

    if (t == NULL)
        return 0;
    l = height(t->left);
    r = height(t->right);
    return 1 + (l > r ? l : r);
}

static int count(const Node *t)
{
    return t == NULL ? 0 : 1 + count(t->left) + count(t->right);
}

static void clear(Node **root)
{
    if (*root) {
        clear(&(*root)->left);
        clear(&(*root)->right);
        free(*root);
        *root = NULL;
    }
}

/* reads an integer, skipping anything that is not a number */
static int read_int(int *value)
{
    int got;

    while ((got = scanf("%d", value)) != 1) {
        if (got == EOF || scanf("%*s") == EOF)
            return 0;
        printf("Please enter a number: ");
    }
    return 1;
}

static void menu(void)
{
    printf("\n1.Insert  2.Search  3.Delete  4.Display  5.Min/Max/Height/Count"
           "  6.Clear  0.Exit\nChoice: ");
}

int main(void)
{
    Node *root = NULL;
    int choice, key, n, i;

    for (;;) {
        menu();
        if (!read_int(&choice) || choice == 0)
            break;

        switch (choice) {
        case 1:
            printf("How many keys? ");
            if (!read_int(&n))
                break;
            printf("Enter the keys: ");
            for (i = 0; i < n && read_int(&key); i++)
                insert(&root, key);
            display(root);
            break;
        case 2:
            printf("Key to search: ");
            if (!read_int(&key))
                break;
            printf("Recursive search: %s\n",
                   search_recursive(root, key) ? "found" : "not found");
            printf("Iterative search: %s\n",
                   search_iterative(root, key) ? "found" : "not found");
            break;
        case 3:
            printf("Key to delete: ");
            if (!read_int(&key))
                break;
            delete_key(&root, key);
            display(root);
            break;
        case 4:
            display(root);
            break;
        case 5:
            if (root == NULL)
                printf("Tree is empty (height 0, count 0)\n");
            else
                printf("Minimum = %d, Maximum = %d, Height = %d, Nodes = %d\n",
                       minimum(root), maximum(root), height(root), count(root));
            break;
        case 6:
            clear(&root);
            printf("Tree cleared\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    }
    clear(&root);
    return 0;
}
