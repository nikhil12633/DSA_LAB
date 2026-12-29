/* Develop a menu driven Program in C for the following operations on STACK of Integers (Array Implementation of Stack with maximum size MAX >15).
a. Push an Element on to Stack.
b. Pop an Element from Stack.
c. Demonstrate Overflow and Underflow situations on Stack.
d. Display the status of Stack at any given point of time.
e. Exit.
Support structured program with appropriate functions for each of the above operations.*/
#include <stdio.h>
#include <stdlib.h>

#define MAX 16

int stack[MAX];
int top = -1;

void push(int value) {
    if (top == MAX - 1) {
        printf("\n[OVERFLOW] Stack is full! Cannot push element %d. (MAX = %d)\n", value, MAX);
        return;
    }
    top++;
    stack[top] = value;
    printf("\nElement %d successfully pushed onto the stack.\n", value);
}

void pop() {
    if (top == -1) {
        printf("\n[UNDERFLOW] Stack is empty! No element to pop.\n");
        return;
    }
    int poppedValue = stack[top];
    top--;
    printf("\nElement %d successfully popped from the stack.\n", poppedValue);
}

void display() {
    if (top == -1) {
        printf("\nStack Status: Empty (top = -1)\n");
        return;
    }

    printf("\n--- STACK STATUS ---\n");
    printf("Top Index   : %d\n", top);
    printf("Total Items : %d / %d\n", top + 1, MAX);
    printf("Stack Elements (from top to bottom):\n");
    for (int i = top; i >= 0; i--) {
        if (i == top) {
            printf("  [%d] -> %d  <-- TOP\n", i, stack[i]);
        } else {
            printf("  [%d] -> %d\n", i, stack[i]);
        }
    }
}

int main() {
    int choice, val;

    while (1) {
        printf("\n============= STACK MENU (MAX: %d) =============\n", MAX);
        printf("1. Push an Element\n");
        printf("2. Pop an Element\n");
        printf("3. Display Stack Status\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Exiting program.\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("Enter integer element to push: ");
                scanf("%d", &val);
                push(val);
                break;

            case 2:
                pop();
                break;

            case 3:
                display();
                break;

            case 4:
                printf("Exiting program. Goodbye!\n");
                return 0;

            default:
                printf("Invalid choice! Please select an option between 1 and 4.\n");
        }
    }

    return 0;
}
