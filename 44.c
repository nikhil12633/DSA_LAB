#include <stdio.h>
#include <stdlib.h>

#define MAX 5  // Maximum capacity of the printer queue

int queue[MAX];
int front = -1;
int rear = -1;

// Function to add a print job to the Printer Queue (Enqueue)
void addJob() {
    if (rear == MAX - 1) {
        printf("\n[Overflow Error] Printer Queue is full! Cannot add more print jobs.\n");
        return;
    }

    int jobId;
    printf("Enter Print Job ID (integer): ");
    scanf("%d", &jobId);

    if (front == -1) {
        front = 0; // First job being added
    }
    rear++;
    queue[rear] = jobId;
    printf("Print Job %d added to the queue.\n", jobId);
}

// Function to process a print job from the Printer Queue (Dequeue)
void processJob() {
    if (front == -1 || front > rear) {
        printf("\n[Underflow Error] Printer Queue is empty! No print jobs to process.\n");
        front = -1;
        rear = -1;
        return;
    }

    printf("\nProcessing Print Job ID: %d\n", queue[front]);
    front++;

    // Reset queue pointers if all jobs are processed
    if (front > rear) {
        front = -1;
        rear = -1;
    }
}

// Function to display the number of print jobs currently waiting
void displayQueueCount() {
    if (front == -1 || front > rear) {
        printf("\nNumber of print jobs currently waiting: 0 (Queue is empty)\n");
        return;
    }

    int count = rear - front + 1;
    printf("\nNumber of print jobs currently waiting: %d\n", count);
    printf("Waiting Job IDs: ");
    for (int i = front; i <= rear; i++) {
        printf("%d ", queue[i]);
    }
    printf("\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n--- PRINTER QUEUE SIMULATION MENU ---\n");
        printf("a. Add a print job to the Printer Queue\n");
        printf("b. Process a print job from the Printer Queue\n");
        printf("c. Display number of print jobs waiting\n");
        printf("d. Demonstrate Queue overflow/underflow (Auto-tested via choices a & b)\n");
        printf("e. Exit\n");
        printf("Enter your choice (1-5 or a-e): ");

        char ch;
        scanf(" %c", &ch);

        switch (ch) {
            case '1':
            case 'a':
            case 'A':
                addJob();
                break;

            case '2':
            case 'b':
            case 'B':
                processJob();
                break;

            case '3':
            case 'c':
            case 'C':
                displayQueueCount();
                break;

            case '4':
            case 'd':
            case 'D':
                printf("\n--- Demonstration Guidelines ---\n");
                printf("- Overflow occurs when you try to use option 'a' more than %d times when the queue is full.\n", MAX);
                printf("- Underflow occurs when you try to use option 'b' when the queue is empty.\n");
                break;

            case '5':
            case 'e':
            case 'E':
                printf("\nExiting Printer Queue Simulation. Goodbye!\n");
                exit(0);

            default:
                printf("\nInvalid choice! Please select a valid option.\n");
        }
    }

    return 0;
}
