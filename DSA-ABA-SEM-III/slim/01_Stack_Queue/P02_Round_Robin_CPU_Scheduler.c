/* P02: Round Robin CPU scheduling simulated with a circular queue */
#include <stdio.h>
#define MAX 50

typedef struct { int pid, at, bt, rt, ct; } Proc;

static int q[MAX + 1];
static int front = 0, rear = 0, cnt = 0;
static void enqueue(int x) { q[rear] = x; rear = (rear + 1) % (MAX + 1); cnt++; }
static int  dequeue(void)  { int x = q[front]; front = (front + 1) % (MAX + 1); cnt--; return x; }

int main(void) {
    int n, quantum;
    Proc p[MAX];
    if (scanf("%d %d", &n, &quantum) != 2 || n < 1 || n > MAX || quantum < 1) { printf("Error: invalid input\n"); return 1; }
    for (int i = 0; i < n; i++) {
        if (scanf("%d %d %d", &p[i].pid, &p[i].at, &p[i].bt) != 3 || p[i].bt < 1 || p[i].at < 0) { printf("Error: invalid process data\n"); return 1; }
        p[i].rt = p[i].bt; p[i].ct = 0;
    }
    /* stable insertion sort on arrival time */
    for (int i = 1; i < n; i++) {
        Proc k = p[i]; int j = i - 1;
        while (j >= 0 && p[j].at > k.at) { p[j + 1] = p[j]; j--; }
        p[j + 1] = k;
    }

    int time = 0, next = 0, done = 0;
    printf("Time quantum = %d\nGantt chart (start-end : process)\n", quantum);
    while (next < n && p[next].at <= time) enqueue(next++);
    while (done < n) {
        if (cnt == 0) {                       /* CPU idle until next arrival */
            printf("  %3d-%-3d : IDLE\n", time, p[next].at);
            time = p[next].at;
            while (next < n && p[next].at <= time) enqueue(next++);
            continue;
        }
        int idx = dequeue();
        int run = p[idx].rt < quantum ? p[idx].rt : quantum;
        printf("  %3d-%-3d : P%d\n", time, time + run, p[idx].pid);
        time += run; p[idx].rt -= run;
        while (next < n && p[next].at <= time) enqueue(next++);   /* arrivals first */
        if (p[idx].rt > 0) enqueue(idx); else { p[idx].ct = time; done++; }
    }

    double tw = 0, tt = 0;
    printf("\nPID  AT  BT  CT  TAT  WT\n");
    for (int i = 0; i < n; i++) {
        int tat = p[i].ct - p[i].at, wt = tat - p[i].bt;
        tw += wt; tt += tat;
        printf("P%-3d %2d  %2d  %2d  %3d  %2d\n", p[i].pid, p[i].at, p[i].bt, p[i].ct, tat, wt);
    }
    printf("Average turnaround time = %.2f\nAverage waiting time    = %.2f\n", tt / n, tw / n);
    return 0;
}
