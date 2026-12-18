/* P11: Contact directory using a hash table with separate chaining */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define M 7                      /* small table on purpose, so collisions are visible */

typedef struct Entry { char name[32]; char phone[16]; struct Entry *next; } Entry;
static Entry *table[M];
static int count = 0;

static int hash(const char *s) { unsigned h = 0; while (*s) h = h * 31 + (unsigned char)*s++; return (int)(h % M); }

static Entry *find(const char *name) {
    for (Entry *e = table[hash(name)]; e; e = e->next) if (strcmp(e->name, name) == 0) return e;
    return NULL;
}
static void insert(const char *name, const char *phone) {
    Entry *e = find(name);
    if (e) { strcpy(e->phone, phone); printf("Updated %s (bucket %d)\n", name, hash(name)); return; }
    e = malloc(sizeof *e); strcpy(e->name, name); strcpy(e->phone, phone);
    int h = hash(name); e->next = table[h]; table[h] = e; count++;
    printf("Inserted %s -> bucket %d%s\n", name, h, e->next ? " (collision, chained)" : "");
}
static void removeKey(const char *name) {
    int h = hash(name);
    for (Entry **pp = &table[h]; *pp; pp = &(*pp)->next)
        if (strcmp((*pp)->name, name) == 0) { Entry *d = *pp; *pp = d->next; free(d); count--; printf("Deleted %s\n", name); return; }
    printf("Delete %s: not found\n", name);
}
int main(void) {
    char c, name[32], phone[16];
    while (scanf(" %c", &c) == 1) {
        if (c == 'I') { scanf("%31s %15s", name, phone); insert(name, phone); }
        else if (c == 'S') {
            scanf("%31s", name); Entry *e = find(name);
            if (e) printf("Found %s: %s\n", e->name, e->phone); else printf("Search %s: not found\n", name);
        }
        else if (c == 'D') { scanf("%31s", name); removeKey(name); }
        else if (c == 'P') {
            printf("Hash table (size %d):\n", M);
            for (int i = 0; i < M; i++) {
                printf("  [%d]", i);
                for (Entry *e = table[i]; e; e = e->next) printf(" -> %s:%s", e->name, e->phone);
                printf("\n");
            }
            printf("Load factor = %d/%d = %.2f\n", count, M, (double)count / M);
        }
    }
    return 0;
}
