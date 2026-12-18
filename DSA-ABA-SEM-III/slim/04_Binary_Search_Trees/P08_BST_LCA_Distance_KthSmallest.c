/* P08: BST queries: Lowest Common Ancestor, distance between nodes, k-th smallest */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int d; struct Node *l, *r; } Node;
static Node *newNode(int k) { Node *t = malloc(sizeof *t); t->d = k; t->l = t->r = NULL; return t; }
static Node *insert(Node *r, int k) {
    if (!r) return newNode(k);
    if (k < r->d) r->l = insert(r->l, k); else if (k > r->d) r->r = insert(r->r, k);
    return r;
}
/* depth in edges, -1 if absent */
static int depth(Node *r, int k) { int d = 0; while (r) { if (k == r->d) return d; r = k < r->d ? r->l : r->r; d++; } return -1; }
static Node *lca(Node *r, int a, int b) {
    while (r) {
        if (a < r->d && b < r->d) r = r->l;
        else if (a > r->d && b > r->d) r = r->r;
        else return r;
    }
    return NULL;
}
static int counter, answer, found;
static void kth(Node *r, int k) {
    if (!r || found) return;
    kth(r->l, k);
    if (found) return;
    if (++counter == k) { answer = r->d; found = 1; return; }
    kth(r->r, k);
}
int main(void) {
    int n, k, q, a, b; char c; Node *root = NULL;
    if (scanf("%d", &n) != 1 || n < 1) { printf("Error: invalid n\n"); return 1; }
    for (int i = 0; i < n; i++) { scanf("%d", &k); root = insert(root, k); }
    if (scanf("%d", &q) != 1) return 0;
    while (q--) {
        if (scanf(" %c", &c) != 1) break;
        if (c == 'L') {
            scanf("%d %d", &a, &b);
            int da = depth(root, a), db = depth(root, b);
            if (da < 0 || db < 0) { printf("LCA(%d,%d): one or both keys not in tree\n", a, b); continue; }
            Node *x = lca(root, a, b);
            printf("LCA(%d,%d) = %d, distance = %d\n", a, b, x->d, da + db - 2 * depth(root, x->d));
        } else if (c == 'K') {
            scanf("%d", &k); counter = 0; found = 0; kth(root, k);
            if (found) printf("%d-th smallest = %d\n", k, answer);
            else printf("%d-th smallest: tree has fewer than %d nodes\n", k, k);
        }
    }
    return 0;
}
