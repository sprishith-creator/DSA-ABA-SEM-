/* P04: Iterative (stack-based) inorder/preorder/postorder + zigzag level-order traversal */
#include <stdio.h>
#include <stdlib.h>
#define MAX 100

typedef struct Node { int data; struct Node *l, *r; } Node;
static Node *newNode(int v) { Node *t = malloc(sizeof *t); t->data = v; t->l = t->r = NULL; return t; }

/* level-order array input, -1 means NULL child */
static Node *build(int a[], int n) {
    if (n == 0 || a[0] == -1) return NULL;
    Node *root = newNode(a[0]), *q[MAX]; int f = 0, r = 0, i = 1;
    q[r++] = root;
    while (f < r && i < n) {
        Node *c = q[f++];
        if (i < n) { if (a[i] != -1) { c->l = newNode(a[i]); q[r++] = c->l; } i++; }
        if (i < n) { if (a[i] != -1) { c->r = newNode(a[i]); q[r++] = c->r; } i++; }
    }
    return root;
}
static void inorder(Node *root) {
    Node *st[MAX]; int top = -1; Node *c = root;
    while (c || top >= 0) {
        while (c) { st[++top] = c; c = c->l; }
        c = st[top--]; printf("%d ", c->data); c = c->r;
    }
}
static void preorder(Node *root) {
    if (!root) return;
    Node *st[MAX]; int top = -1; st[++top] = root;
    while (top >= 0) {
        Node *c = st[top--]; printf("%d ", c->data);
        if (c->r) st[++top] = c->r;
        if (c->l) st[++top] = c->l;
    }
}
static void postorder(Node *root) {          /* two-stack method */
    if (!root) return;
    Node *s1[MAX], *s2[MAX]; int t1 = -1, t2 = -1; s1[++t1] = root;
    while (t1 >= 0) {
        Node *c = s1[t1--]; s2[++t2] = c;
        if (c->l) s1[++t1] = c->l;
        if (c->r) s1[++t1] = c->r;
    }
    while (t2 >= 0) printf("%d ", s2[t2--]->data);
}
static void zigzag(Node *root) {
    if (!root) return;
    Node *q[MAX]; int f = 0, r = 0, level = 0; q[r++] = root;
    while (f < r) {
        int sz = r - f; int vals[MAX];
        for (int i = 0; i < sz; i++) {
            Node *c = q[f++]; vals[i] = c->data;
            if (c->l) q[r++] = c->l;
            if (c->r) q[r++] = c->r;
        }
        printf("  Level %d: ", level);
        if (level % 2 == 0) for (int i = 0; i < sz; i++) printf("%d ", vals[i]);
        else                for (int i = sz - 1; i >= 0; i--) printf("%d ", vals[i]);
        printf("\n"); level++;
    }
}
int main(void) {
    int n, a[MAX];
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) { printf("Error: invalid n\n"); return 1; }
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    Node *root = build(a, n);
    if (!root) { printf("Empty tree\n"); return 0; }
    printf("Inorder   : "); inorder(root);   printf("\n");
    printf("Preorder  : "); preorder(root);  printf("\n");
    printf("Postorder : "); postorder(root); printf("\n");
    printf("Zigzag level order:\n"); zigzag(root);
    return 0;
}
