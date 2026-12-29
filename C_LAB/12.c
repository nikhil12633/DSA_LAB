#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 50
#define NAME 50

typedef struct Adj { int v; struct Adj *next; } Adj;
typedef struct { int n; char name[MAX][NAME]; Adj *head[MAX]; } Graph;

int cityIndex(Graph *g, const char *s) {
    for (int i = 0; i < g->n; ++i) if (strcmp(g->name[i], s) == 0) return i;
    return -1;
}
void freeGraph(Graph *g) {
    for (int i = 0; i < MAX; ++i) {
        Adj *p = g->head[i];
        while (p) { Adj *q = p; p = p->next; free(q); }
        g->head[i] = NULL;
    }
    g->n = 0;
}
int addEdge(Graph *g, int a, int b) {
    Adj *p = malloc(sizeof *p), *q = malloc(sizeof *q);
    if (!p || !q) { free(p); free(q); return 0; }
    p->v = b; p->next = g->head[a]; g->head[a] = p;
    q->v = a; q->next = g->head[b]; g->head[b] = q;
    return 1;
}
void createGraph(Graph *g) {
    freeGraph(g);
    printf("Number of cities (1-%d): ", MAX);
    if (scanf("%d", &g->n) != 1 || g->n < 1 || g->n > MAX) { puts("Invalid count."); g->n = 0; return; }
    for (int i = 0; i < g->n; ++i) {
        printf("City %d name: ", i + 1);
        scanf(" %49[^\n]", g->name[i]);
        g->head[i] = NULL;
    }
    int roads; printf("Number of roads: ");
    if (scanf("%d", &roads) != 1 || roads < 0) { puts("Invalid road count."); freeGraph(g); return; }
    for (int i = 0; i < roads; ++i) {
        char a[NAME], b[NAME]; printf("Road %d (city1 city2): ", i + 1);
        scanf(" %49[^\n]", a); /* read first full line is not suitable for two names */
        printf("Enter second city name: "); scanf(" %49[^\n]", b);
        int x = cityIndex(g, a), y = cityIndex(g, b);
        if (x < 0 || y < 0 || x == y) { puts("Invalid city pair; road skipped."); continue; }
        if (!addEdge(g, x, y)) puts("Memory allocation failed.");
    }
}
void display(Graph *g) {
    if (!g->n) { puts("Graph is empty."); return; }
    for (int i = 0; i < g->n; ++i) {
        printf("%s -> ", g->name[i]);
        for (Adj *p = g->head[i]; p; p = p->next) printf("%s%s", g->name[p->v], p->next ? " -> " : "");
        if (!g->head[i]) printf("(no roads)");
        putchar('\n');
    }
}
void bfs(Graph *g, int start, int seen[]) {
    int q[MAX], front = 0, rear = 0;
    for (int i = 0; i < g->n; ++i) seen[i] = 0;
    seen[start] = 1; q[rear++] = start;
    while (front < rear) {
        int u = q[front++];
        for (Adj *p = g->head[u]; p; p = p->next)
            if (!seen[p->v]) { seen[p->v] = 1; q[rear++] = p->v; }
    }
}
int main(void) {
    Graph g = {0}; int ch;
    do {
        puts("\n1.Create graph  2.Display graph  3.Reachable cities  4.Check connection  5.Exit");
        printf("Choice: "); if (scanf("%d", &ch) != 1) break;
        if (ch == 1) createGraph(&g);
        else if (ch == 2) display(&g);
        else if (ch == 3 || ch == 4) {
            if (!g.n) { puts("Create graph first."); continue; }
            char a[NAME], b[NAME]; int seen[MAX];
            printf("Starting city: "); scanf(" %49[^\n]", a);
            int x = cityIndex(&g, a);
            if (x < 0) { puts("City not found."); continue; }
            bfs(&g, x, seen);
            if (ch == 3) {
                printf("Reachable from %s: ", a);
                for (int i = 0; i < g.n; ++i) if (i != x && seen[i]) printf("%s  ", g.name[i]);
                puts("");
            } else {
                printf("Second city: "); scanf(" %49[^\n]", b);
                int y = cityIndex(&g, b);
                if (y < 0) puts("City not found.");
                else printf("%s\n", seen[y] ? "Connected" : "Not connected");
            }
        } else if (ch != 5) puts("Invalid choice.");
    } while (ch != 5);
    freeGraph(&g); return 0;
}

