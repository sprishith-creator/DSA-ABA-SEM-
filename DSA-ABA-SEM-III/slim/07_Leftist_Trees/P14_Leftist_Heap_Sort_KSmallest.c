/* P14: Heap sort + k smallest using a leftist heap built by queue-based pairwise merging (O(n)) */
#include <stdio.h>
#include <stdlib.h>
#define MAX 1000

typedef struct Node { int key, npl; struct Node *left, *right; } Node;
static int npl(Node *t) { return t ? t->npl : -1; }
static Node *newNode(int k) { Node *t = malloc(sizeof *t); t->key = k; t->npl = 0; t->left = t->right = NULL; return t; }
static Node *merge(Node *a, Node *b) {
    if (!a) return b;
    if (!b) return a;
    if (a->key > b->key) { Node *t = a; a = b; b = t; }
    a->right = merge(a->right, b);
    if (npl(a->left) < npl(a->right)) { Node *t = a->left; a->left = a->right; a->right = t; }
    a->npl = npl(a->right) + 1;
    return a;
}
int main(void) {
    int n, k, a[MAX];
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) { printf("Error: invalid n\n"); return 1; }
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    if (scanf("%d", &k) != 1 || k < 0) k = 0;
    if (k > n) k = n;

    /* Build: put n single-node heaps in a queue; merge the front two and re-enqueue until one remains */
    Node **q = malloc((2 * n + 1) * sizeof *q); int f = 0, r = 0, merges = 0;
    for (int i = 0; i < n; i++) q[r++] = newNode(a[i]);
    while (r - f > 1) { Node *x = q[f++], *y = q[f++]; q[r++] = merge(x, y); merges++; }
    Node *root = q[f];
    printf("Built leftist heap with %d pairwise merges (root = %d, npl = %d)\n", merges, root->key, root->npl);

    printf("Sorted ascending: ");
    int out[MAX], m = 0;
    while (root) { Node *l = root->left, *r2 = root->right; out[m++] = root->key; free(root); root = merge(l, r2); }
    for (int i = 0; i < m; i++) printf("%d ", out[i]);
    printf("\n%d smallest      : ", k);
    for (int i = 0; i < k; i++) printf("%d ", out[i]);
    printf("\n");
    return 0;
}
