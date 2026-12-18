/* P09: Graph traversals (BFS, DFS) on adjacency lists + connected components */
#include <stdio.h>
#include <stdlib.h>
#define MAXV 100

typedef struct Adj { int v; struct Adj *next; } Adj;
static Adj *adj[MAXV];
static int visited[MAXV], V;

static void addDirected(int u, int v) {            /* sorted insert, ignores duplicates */
    Adj **pp = &adj[u];
    while (*pp && (*pp)->v < v) pp = &(*pp)->next;
    if (*pp && (*pp)->v == v) return;
    Adj *n = malloc(sizeof *n); n->v = v; n->next = *pp; *pp = n;
}
static void bfs(int s) {
    int q[MAXV], f = 0, r = 0;
    for (int i = 0; i < V; i++) visited[i] = 0;
    visited[s] = 1; q[r++] = s;
    while (f < r) {
        int u = q[f++]; printf("%d ", u);
        for (Adj *p = adj[u]; p; p = p->next) if (!visited[p->v]) { visited[p->v] = 1; q[r++] = p->v; }
    }
}
static void dfs(int u, int collect) {
    visited[u] = 1; printf("%d ", u);
    for (Adj *p = adj[u]; p; p = p->next) if (!visited[p->v]) dfs(p->v, collect);
}
int main(void) {
    int E, u, v, s;
    if (scanf("%d %d", &V, &E) != 2 || V < 1 || V > MAXV || E < 0) { printf("Error: invalid graph size\n"); return 1; }
    for (int i = 0; i < E; i++) {
        if (scanf("%d %d", &u, &v) != 2 || u < 0 || v < 0 || u >= V || v >= V) { printf("Error: invalid edge %d\n", i + 1); return 1; }
        addDirected(u, v); addDirected(v, u);
    }
    if (scanf("%d", &s) != 1 || s < 0 || s >= V) { printf("Error: invalid start vertex\n"); return 1; }

    printf("Adjacency list:\n");
    for (int i = 0; i < V; i++) { printf("  %d ->", i); for (Adj *p = adj[i]; p; p = p->next) printf(" %d", p->v); printf("\n"); }
    printf("BFS from %d : ", s); bfs(s); printf("\n");
    for (int i = 0; i < V; i++) visited[i] = 0;
    printf("DFS from %d : ", s); dfs(s, 0); printf("\n");

    for (int i = 0; i < V; i++) visited[i] = 0;
    int comps = 0;
    printf("Connected components:\n");
    for (int i = 0; i < V; i++) if (!visited[i]) { printf("  Component %d: ", ++comps); dfs(i, 1); printf("\n"); }
    printf("Total components = %d (graph is %s)\n", comps, comps == 1 ? "connected" : "disconnected");
    return 0;
}
