/* P06: Double-threaded BST: forward/reverse inorder and successor/predecessor queries */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left, *right;
    int lthread, rthread;        /* 1 => link is a thread (predecessor / successor) */
} Node;

static Node *newNode(int k) {
    Node *t = malloc(sizeof *t);
    t->data = k; t->left = t->right = NULL; t->lthread = t->rthread = 1;
    return t;
}
static Node *insert(Node *root, int k) {
    if (!root) return newNode(k);
    Node *par = root;
    for (;;) {
        if (k == par->data) { printf("Duplicate %d ignored\n", k); return root; }
        if (k < par->data) { if (par->lthread) break; par = par->left; }
        else               { if (par->rthread) break; par = par->right; }
    }
    Node *nd = newNode(k);
    if (k < par->data) { nd->left = par->left; nd->right = par; par->left = nd; par->lthread = 0; }
    else               { nd->right = par->right; nd->left = par; par->right = nd; par->rthread = 0; }
    return root;
}
static Node *leftmost(Node *c)  { while (c && !c->lthread) c = c->left;  return c; }
static Node *rightmost(Node *c) { while (c && !c->rthread) c = c->right; return c; }
static Node *succ(Node *c) { return c->rthread ? c->right : leftmost(c->right); }
static Node *pred(Node *c) { return c->lthread ? c->left  : rightmost(c->left); }
static Node *search(Node *r, int k) {
    while (r) {
        if (k == r->data) return r;
        if (k < r->data) r = r->lthread ? NULL : r->left;
        else             r = r->rthread ? NULL : r->right;
    }
    return NULL;
}
int main(void) {
    int n, k, q; Node *root = NULL;
    if (scanf("%d", &n) != 1 || n < 1) { printf("Error: invalid n\n"); return 1; }
    for (int i = 0; i < n; i++) { if (scanf("%d", &k) != 1) break; root = insert(root, k); }
    printf("Forward inorder : ");
    for (Node *c = leftmost(root); c; c = succ(c)) printf("%d ", c->data);
    printf("\nReverse inorder : ");
    for (Node *c = rightmost(root); c; c = pred(c)) printf("%d ", c->data);
    printf("\n");
    if (scanf("%d", &q) != 1) return 0;
    while (q--) {
        if (scanf("%d", &k) != 1) break;
        Node *x = search(root, k);
        if (!x) { printf("Key %d: not found\n", k); continue; }
        Node *s = succ(x), *p = pred(x);
        printf("Key %d: predecessor = ", k);
        if (p) printf("%d", p->data); else printf("none");
        printf(", successor = ");
        if (s) printf("%d", s->data); else printf("none");
        printf("\n");
    }
    return 0;
}
