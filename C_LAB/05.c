#include <stdio.h>
#include <stdlib.h>
typedef struct Node { int coeff, power; struct Node *next; } Node;
Node *header(void) {
    Node *h = malloc(sizeof *h);
    if (!h) { perror("malloc"); exit(EXIT_FAILURE); }
    h->coeff = 0; h->power = -1; h->next = h; return h;
}
void insert(Node *h, int c, int p) {
    if (!c) return;
    Node *prev = h, *cur = h->next;
    while (cur != h && cur->power > p) { prev = cur; cur = cur->next; }
    if (cur != h && cur->power == p) {
        cur->coeff += c;
        if (!cur->coeff) { prev->next = cur->next; free(cur); }
        return;
    }
    Node *n = malloc(sizeof *n);
    if (!n) { perror("malloc"); exit(EXIT_FAILURE); }
    n->coeff = c; n->power = p; n->next = cur; prev->next = n;
}
Node *readPoly(void) {
    Node *h = header(); int n, c, p;
    printf("Number of terms: "); if (scanf("%d", &n) != 1 || n < 0) { puts("Invalid count."); return h; }
    for (int i = 0; i < n; ++i) {
        printf("Term %d (coefficient power): ", i + 1);
        if (scanf("%d%d", &c, &p) != 2 || p < 0) { puts("Invalid term; skipped."); continue; }
        insert(h, c, p);
    }
    return h;
}
void display(Node *h) {
    Node *p = h->next; int first = 1;
    if (p == h) { printf("0\n"); return; }
    while (p != h) {
        int c = p->coeff;
        if (!first) printf(c < 0 ? " - " : " + "); else if (c < 0) printf("-");
        int a = abs(c);
        if (p->power == 0 || a != 1) printf("%d", a);
        if (p->power > 0) { printf("x"); if (p->power > 1) printf("^%d", p->power); }
        first = 0; p = p->next;
    }
    putchar('\n');
}
Node *add(Node *a, Node *b) {
    Node *s = header(), *p = a->next, *q = b->next;
    while (p != a && q != b) {
        if (p->power > q->power) { insert(s, p->coeff, p->power); p = p->next; }
        else if (q->power > p->power) { insert(s, q->coeff, q->power); q = q->next; }
        else { insert(s, p->coeff + q->coeff, p->power); p = p->next; q = q->next; }
    }
    while (p != a) { insert(s, p->coeff, p->power); p = p->next; }
    while (q != b) { insert(s, q->coeff, q->power); q = q->next; }
    return s;
}
void destroy(Node *h) { Node *p = h->next; while (p != h) { Node *t = p; p = p->next; free(t); } free(h); }
int main(void) {
    puts("Enter POLY1"); Node *a = readPoly();
    puts("Enter POLY2"); Node *b = readPoly();
    Node *s = add(a, b);
    printf("POLY1 = "); display(a); printf("POLY2 = "); display(b); printf("POLYSUM = "); display(s);
    destroy(a); destroy(b); destroy(s); return 0;
}

