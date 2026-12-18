/* P03: Construct a binary tree from preorder + inorder, then print postorder/level-order */
#include <stdio.h>
#include <stdlib.h>
#define MAX 100

typedef struct Node { int data; struct Node *l, *r; } Node;
static int pre[MAX], in[MAX], preIdx = 0, n;

static Node *newNode(int v) { Node *t = malloc(sizeof *t); t->data = v; t->l = t->r = NULL; return t; }
static int findIn(int lo, int hi, int v) { for (int i = lo; i <= hi; i++) if (in[i] == v) return i; return -1; }

static Node *build(int lo, int hi) {
    if (lo > hi) return NULL;
    if (preIdx >= n) { printf("Error: traversals do not describe the same tree\n"); exit(1); }
    int v = pre[preIdx++];
    int k = findIn(lo, hi, v);
    if (k < 0) { printf("Error: traversals do not describe the same tree\n"); exit(1); }
    Node *t = newNode(v);
    t->l = build(lo, k - 1);
    t->r = build(k + 1, hi);
    return t;
}
static void postorder(Node *t) { if (!t) return; postorder(t->l); postorder(t->r); printf("%d ", t->data); }
static int height(Node *t) { if (!t) return 0; int a = height(t->l), b = height(t->r); return 1 + (a > b ? a : b); }
static int leaves(Node *t) { if (!t) return 0; if (!t->l && !t->r) return 1; return leaves(t->l) + leaves(t->r); }
static void levelorder(Node *root) {
    Node *q[MAX]; int f = 0, r = 0; q[r++] = root;
    while (f < r) { Node *c = q[f++]; printf("%d ", c->data); if (c->l) q[r++] = c->l; if (c->r) q[r++] = c->r; }
}

int main(void) {
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) { printf("Error: invalid n\n"); return 1; }
    for (int i = 0; i < n; i++) scanf("%d", &pre[i]);
    for (int i = 0; i < n; i++) scanf("%d", &in[i]);
    Node *root = build(0, n - 1);
    printf("Postorder   : "); postorder(root); printf("\n");
    printf("Level order : "); levelorder(root); printf("\n");
    printf("Height      : %d (levels)\n", height(root));
    printf("Leaf nodes  : %d\n", leaves(root));
    return 0;
}
