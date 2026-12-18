/* P05: Right-threaded BST: insertion and stack-free, recursion-free inorder traversal */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left, *right;
    int rthread;                 /* 1 => right points to inorder successor (thread) */
} Node;

static Node *newNode(int k) {
    Node *t = malloc(sizeof *t);
    t->data = k; t->left = t->right = NULL; t->rthread = 0;
    return t;
}
static Node *insert(Node *root, int k) {
    Node *par = NULL, *cur = root;
    while (cur) {
        if (k == cur->data) { printf("Duplicate %d ignored\n", k); return root; }
        par = cur;
        if (k < cur->data) cur = cur->left;
        else cur = cur->rthread ? NULL : cur->right;
    }
    Node *nd = newNode(k);
    if (!par) return nd;
    if (k < par->data) { nd->right = par; nd->rthread = 1; par->left = nd; }   /* successor = parent */
    else { nd->right = par->right; nd->rthread = par->rthread; par->right = nd; par->rthread = 0; }
    return root;
}
static void inorder(Node *root) {
    if (!root) return;
    Node *c = root;
    while (c->left) c = c->left;
    while (c) {
        printf("%d ", c->data);
        if (c->rthread) c = c->right;
        else { c = c->right; while (c && c->left) c = c->left; }
    }
}
static void showLinks(Node *root) {
    if (!root) return;
    Node *c = root;
    while (c->left) c = c->left;
    while (c) {
        printf("  %3d | left=", c->data);
        if (c->left) printf("%-3d", c->left->data); else printf("NIL");
        printf(" | right=");
        if (c->right) printf("%-3d", c->right->data); else printf("NIL");
        printf(" (%s)\n", c->rthread ? "thread" : "child");
        if (c->rthread) c = c->right;
        else { c = c->right; while (c && c->left) c = c->left; }
    }
}
int main(void) {
    int n, k; Node *root = NULL;
    if (scanf("%d", &n) != 1 || n < 0) { printf("Error: invalid n\n"); return 1; }
    for (int i = 0; i < n; i++) { if (scanf("%d", &k) != 1) break; root = insert(root, k); }
    if (!root) { printf("Tree is empty\n"); return 0; }
    printf("Inorder (no stack, no recursion): "); inorder(root); printf("\n");
    printf("Node links:\n"); showLinks(root);
    return 0;
}
