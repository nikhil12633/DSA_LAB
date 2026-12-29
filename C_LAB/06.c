#include <stdio.h>
#include <stdlib.h>
typedef struct Node { int data; struct Node *left, *right; } Node;
Node *newNode(int x) {
    Node *p = malloc(sizeof *p);
    if (!p) { perror("malloc"); exit(EXIT_FAILURE); }
    p->data = x; p->left = p->right = NULL; return p;
}
Node *createTree(void) {
    int n, x; printf("Number of nodes: ");
    if (scanf("%d", &n) != 1 || n <= 0) return NULL;
    Node **q = malloc((size_t)n * sizeof *q);
    if (!q) { perror("malloc"); exit(EXIT_FAILURE); }
    printf("Root value: "); scanf("%d", &x);
    Node *root = newNode(x); int front = 0, rear = 0; q[rear++] = root;
    while (rear < n) {
        Node *p = q[front++];
        printf("Left child of %d: ", p->data); scanf("%d", &x);
        p->left = newNode(x); q[rear++] = p->left;
        if (rear < n) {
            printf("Right child of %d: ", p->data); scanf("%d", &x);
            p->right = newNode(x); q[rear++] = p->right;
        }
    }
    free(q); return root;
}
void preorder(Node *r) { if (r) { printf("%d ", r->data); preorder(r->left); preorder(r->right); } }
void inorder(Node *r) { if (r) { inorder(r->left); printf("%d ", r->data); inorder(r->right); } }
void postorder(Node *r) { if (r) { postorder(r->left); postorder(r->right); printf("%d ", r->data); } }
void freeTree(Node *r) { if (r) { freeTree(r->left); freeTree(r->right); free(r); } }
int main(void) {
    Node *root = NULL; int ch;
    do {
        puts("\n1.Create tree  2.Preorder  3.Inorder  4.Postorder  5.Exit"); printf("Choice: ");
        if (scanf("%d", &ch) != 1) break;
        switch (ch) {
            case 1: freeTree(root); root = createTree(); break;
            case 2: if (!root) puts("Tree empty."); else { preorder(root); putchar('\n'); } break;
            case 3: if (!root) puts("Tree empty."); else { inorder(root); putchar('\n'); } break;
            case 4: if (!root) puts("Tree empty."); else { postorder(root); putchar('\n'); } break;
            case 5: break;
            default: puts("Invalid choice.");
        }
    } while (ch != 5);
    freeTree(root); return 0;
}

