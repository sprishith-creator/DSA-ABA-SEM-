/* P13: Leftist min-heap: insert, delete-min, peek, merge two heaps, display with npl */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node { int key, npl; struct Node *left, *right; } Node;
static int npl(Node *t) { return t ? t->npl : -1; }
static Node *newNode(int k) { Node *t = malloc(sizeof *t); t->key = k; t->npl = 0; t->left = t->right = NULL; return t; }

static Node *merge(Node *a, Node *b) {
    if (!a) return b;
    if (!b) return a;
    if (a->key > b->key) { Node *t = a; a = b; b = t; }      /* a holds the smaller root */
    a->right = merge(a->right, b);
    if (npl(a->left) < npl(a->right)) { Node *t = a->left; a->left = a->right; a->right = t; }
    a->npl = npl(a->right) + 1;
    return a;
}
static Node *insert(Node *h, int k) { return merge(h, newNode(k)); }
static Node *deleteMin(Node *h, int *out) {
    Node *l = h->left, *r = h->right; *out = h->key; free(h); return merge(l, r);
}
static void show(Node *t, int depth, const char *tag) {
    if (!t) return;
    for (int i = 0; i < depth; i++) printf("    ");
    printf("%s%d (npl=%d)\n", tag, t->key, t->npl);
    show(t->left, depth + 1, "L:"); show(t->right, depth + 1, "R:");
}
int main(void) {
    Node *H[2] = {NULL, NULL}; char c, w; int k;
    while (scanf(" %c", &c) == 1) {
        if (c == 'M') { H[0] = merge(H[0], H[1]); H[1] = NULL; printf("Merged heap B into heap A (B is now empty)\n"); continue; }
        if (scanf(" %c", &w) != 1 || (w != 'A' && w != 'B')) { printf("Error: heap must be A or B\n"); break; }
        int h = (w == 'B');
        if (c == 'I') { scanf("%d", &k); H[h] = insert(H[h], k); printf("Inserted %d into %c\n", k, w); }
        else if (c == 'D') {
            if (!H[h]) printf("Delete-min on %c: heap is empty\n", w);
            else { H[h] = deleteMin(H[h], &k); printf("Deleted min %d from %c\n", k, w); }
        }
        else if (c == 'K') { if (H[h]) printf("Min of %c = %d\n", w, H[h]->key); else printf("Heap %c is empty\n", w); }
        else if (c == 'P') { printf("Heap %c:\n", w); if (!H[h]) printf("    (empty)\n"); else show(H[h], 1, "root:"); }
    }
    return 0;
}
