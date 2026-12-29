#include <stdio.h>
#define MAX 5
int q[MAX], front = 0, rear = 0;
void addJob(void) {
    int id;
    if (rear == MAX) { puts("Queue overflow: queue is full."); return; }
    printf("Print job ID: "); if (scanf("%d", &id) != 1) return;
    q[rear++] = id; puts("Job added.");
}
void processJob(void) {
    if (front == rear) { puts("Queue underflow: no jobs."); return; }
    printf("Processing job %d\n", q[front++]);
    if (front == rear) front = rear = 0;
}
void display(void) {
    printf("Jobs waiting: %d\n", rear - front);
    for (int i = front; i < rear; ++i) printf("%d ", q[i]);
    putchar('\n');
}
int main(void) {
    char ch;
    do {
        puts("\na.Add job  b.Process job  c.Display waiting jobs  d.Overflow/underflow demo  e.Exit");
        printf("Choice: "); if (scanf(" %c", &ch) != 1) break;
        switch (ch) {
            case 'a': case 'A': addJob(); break;
            case 'b': case 'B': processJob(); break;
            case 'c': case 'C': display(); break;
            case 'd': case 'D': puts("Add more than 5 jobs for overflow; process an empty queue for underflow."); break;
            case 'e': case 'E': break;
            default: puts("Invalid choice.");
        }
    } while (ch != 'e' && ch != 'E');
    return 0;
}

