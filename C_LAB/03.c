#include <stdio.h>
#define MAX 16
int stack[MAX], top = -1;
void push(int x) {
    if (top == MAX - 1) { puts("STACK OVERFLOW"); return; }
    stack[++top] = x; printf("%d pushed.\n", x);
}
void pop(void) {
    if (top == -1) { puts("STACK UNDERFLOW"); return; }
    printf("Popped: %d\n", stack[top--]);
}
void display(void) {
    if (top == -1) { puts("Stack is empty."); return; }
    printf("Top -> ");
    for (int i = top; i >= 0; --i) printf("%d ", stack[i]);
    putchar('\n');
}
int main(void) {
    int ch, x;
    do {
        puts("\n1.Push  2.Pop  3.Display  4.Exit"); printf("Choice: ");
        if (scanf("%d", &ch) != 1) return 0;
        switch (ch) {
            case 1: printf("Integer: "); if (scanf("%d", &x) == 1) push(x); break;
            case 2: pop(); break;
            case 3: display(); break;
            case 4: break;
            default: puts("Invalid choice.");
        }
    } while (ch != 4);
    return 0;
}

