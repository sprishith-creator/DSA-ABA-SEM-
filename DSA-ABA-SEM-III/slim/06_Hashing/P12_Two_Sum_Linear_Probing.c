/* P12: Two-Sum solved in O(n) using a hash table with linear probing (open addressing) */
#include <stdio.h>
#include <stdlib.h>

typedef struct { int key, idx, used; } Slot;
static Slot *tab; static int M; static long probes;

static int hash(int k) { return ((k % M) + M) % M; }     /* safe for negative keys */
static int lookup(int key) {
    int h = hash(key);
    while (tab[h].used) { probes++; if (tab[h].key == key) return tab[h].idx; h = (h + 1) % M; }
    probes++; return -1;
}
static void insert(int key, int idx) {
    int h = hash(key);
    while (tab[h].used) { probes++; h = (h + 1) % M; }
    tab[h].key = key; tab[h].idx = idx; tab[h].used = 1;
}
int main(void) {
    int T;
    if (scanf("%d", &T) != 1 || T < 1) { printf("Error: invalid test count\n"); return 1; }
    for (int t = 1; t <= T; t++) {
        int n, target; scanf("%d", &n);
        int *a = malloc(n * sizeof *a);
        for (int i = 0; i < n; i++) scanf("%d", &a[i]);
        scanf("%d", &target);
        M = 2 * n + 1; tab = calloc(M, sizeof *tab); probes = 0;
        int found = 0;
        for (int j = 0; j < n && !found; j++) {
            int i = lookup(target - a[j]);          /* check complement BEFORE inserting a[j] */
            if (i >= 0) { printf("Case %d: indices (%d, %d) -> %d + %d = %d | probes = %ld\n", t, i, j, a[i], a[j], target, probes); found = 1; }
            else insert(a[j], j);
        }
        if (!found) printf("Case %d: no pair sums to %d | probes = %ld\n", t, target, probes);
        free(a); free(tab);
    }
    return 0;
}
