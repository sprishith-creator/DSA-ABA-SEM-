/* P07: BST with insert, search, delete (all 3 cases), traversals, height, min/max */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int d; struct Node *l, *r; } Node;
static Node *newNode(int k) { Node *t = malloc(sizeof *t); t->d = k; t->l = t->r = NULL; return t; }

static Node *insert(Node *r, int k) {
    if (!r) return newNode(k);
    if (k < r->d) r->l = insert(r->l, k);
    else if (k > r->d) r->r = insert(r->r, k);
    else printf("Duplicate %d ignored\n", k);
    return r;
}
static Node *search(Node *r, int k) { while (r && r->d != k) r = k < r->d ? r->l : r->r; return r; }
static Node *minNode(Node *r) { while (r && r->l) r = r->l; return r; }
static Node *maxNode(Node *r) { while (r && r->r) r = r->r; return r; }
static Node *delNode(Node *r, int k) {
    if (!r) return NULL;
    if (k < r->d) r->l = delNode(r->l, k);
    else if (k > r->d) r->r = delNode(r->r, k);
    else {
        if (!r->l) { Node *t = r->r; free(r); return t; }
        if (!r->r) { Node *t = r->l; free(r); return t; }
        Node *m = minNode(r->r);               /* inorder successor */
        r->d = m->d;
        r->r = delNode(r->r, m->d);
    }
    return r;
}
static int height(Node *r) { if (!r) return 0; int a = height(r->l), b = height(r->r); return 1 + (a > b ? a : b); }
static void in(Node *r)   { if (!r) return; in(r->l); printf("%d ", r->d); in(r->r); }
static void pre(Node *r)  { if (!r) return; printf("%d ", r->d); pre(r->l); pre(r->r); }
static void post(Node *r) { if (!r) return; post(r->l); post(r->r); printf("%d ", r->d); }

int main(void) {
    Node *root = NULL; char c; int k;
    while (scanf(" %c", &c) == 1) {
        switch (c) {
            case 'I': scanf("%d", &k); root = insert(root, k); printf("Inserted %d\n", k); break;
            case 'S': scanf("%d", &k); printf(search(root, k) ? "Search %d: FOUND\n" : "Search %d: NOT FOUND\n", k); break;
            case 'D': {
                scanf("%d", &k); Node *t = search(root, k);
                if (!t) { printf("Delete %d: key not present\n", k); break; }
                const char *kind = (!t->l && !t->r) ? "leaf node" : (t->l && t->r) ? "node with two children" : "node with one child";
                root = delNode(root, k); printf("Deleted %d (%s)\n", k, kind); break;
            }
            case 'T': printf("Inorder  : "); in(root);   printf("\nPreorder : "); pre(root);
                      printf("\nPostorder: "); post(root); printf("\n"); break;
            case 'H': printf("Height = %d\n", height(root)); break;
            case 'M':
                if (root) printf("Min = %d, Max = %d\n", minNode(root)->d, maxNode(root)->d);
                else printf("Tree is empty\n");
                break;
            default: printf("Unknown command '%c'\n", c);
        }
    }
    return 0;
}
