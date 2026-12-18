/* P10: Shortest path in a grid maze using BFS, with path reconstruction */
#include <stdio.h>
#define MAXN 50

int main(void) {
    int R, C, sr = -1, sc = -1, er = -1, ec = -1;
    char g[MAXN][MAXN + 2];
    if (scanf("%d %d", &R, &C) != 2 || R < 1 || C < 1 || R > MAXN || C > MAXN) { printf("Error: invalid size\n"); return 1; }
    for (int i = 0; i < R; i++) {
        if (scanf("%s", g[i]) != 1) { printf("Error: missing row\n"); return 1; }
        for (int j = 0; j < C; j++) {
            if (g[i][j] == 'S') { sr = i; sc = j; }
            if (g[i][j] == 'E') { er = i; ec = j; }
        }
    }
    if (sr < 0 || er < 0) { printf("Error: maze needs both S and E\n"); return 1; }

    static int dist[MAXN][MAXN], par[MAXN][MAXN];
    int q[MAXN * MAXN], f = 0, r = 0;
    for (int i = 0; i < R; i++) for (int j = 0; j < C; j++) dist[i][j] = -1;
    int dr[4] = {-1, 1, 0, 0}, dc[4] = {0, 0, -1, 1};
    dist[sr][sc] = 0; par[sr][sc] = -1; q[r++] = sr * C + sc;
    while (f < r && dist[er][ec] < 0) {
        int cur = q[f++], x = cur / C, y = cur % C;
        for (int d = 0; d < 4; d++) {
            int nx = x + dr[d], ny = y + dc[d];
            if (nx < 0 || ny < 0 || nx >= R || ny >= C || g[nx][ny] == '#' || dist[nx][ny] >= 0) continue;
            dist[nx][ny] = dist[x][y] + 1; par[nx][ny] = cur; q[r++] = nx * C + ny;
        }
    }
    if (dist[er][ec] < 0) { printf("No path exists from S to E\n"); return 0; }
    printf("Shortest path length = %d steps\n", dist[er][ec]);
    for (int cur = par[er][ec]; cur != sr * C + sc; cur = par[cur / C][cur % C]) g[cur / C][cur % C] = '*';
    for (int i = 0; i < R; i++) printf("%s\n", g[i]);
    return 0;
}
