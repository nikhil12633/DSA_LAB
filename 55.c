/*Develop a Program in C for the following operations on Singly Circular Linked List (SCLL) with header nodes.
a. Read the polynomial: degree of the polynomial, terms (coefficient and power).
 b. Represent the Polynomial in one variable based on degree.
 c. Find the sum of two polynomials POLY1 and POLY2 and store the result in POLYSUM.
 Support the program with appropriate functions for each of the above operations.*/
#include <stdio.h>
#include <stdlib.h>

// Structure for a node in the Singly Circular Linked List
struct Node {
    int coeff;
    int pow;
    struct Node* next;
};

typedef struct Node* Polynomial;

// Function prototypes
Polynomial createHeaderNode();
void insertTerm(Polynomial head, int coeff, int pow);
Polynomial readPolynomial();
void displayPolynomial(Polynomial head);
Polynomial addPolynomials(Polynomial poly1, Polynomial poly2);

int main() {
    Polynomial poly1 = NULL, poly2 = NULL, polySum = NULL;

    printf("--- Enter First Polynomial (POLY1) ---\n");
    poly1 = readPolynomial();

    printf("\n--- Enter Second Polynomial (POLY2) ---\n");
    poly2 = readPolynomial();

    printf("\n--- Polynomial Representations ---");
    printf("\nPOLY1:    ");
    displayPolynomial(poly1);
    printf("POLY2:    ");
    displayPolynomial(poly2);

    // Add the two polynomials
    polySum = addPolynomials(poly1, poly2);

    printf("\nPOLYSUM:  ");
    displayPolynomial(polySum);

    return 0;
}

// Function to create an empty Singly Circular Linked List with a header node
Polynomial createHeaderNode() {
    Polynomial head = (Polynomial)malloc(sizeof(struct Node));
    if (head == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    head->coeff = 0;
    head->pow = -1; // Flag indicating the header node
    head->next = head; // Points to itself initially
    return head;
}

// Function to insert a term in descending order of powers
void insertTerm(Polynomial head, int coeff, int pow) {
    if (coeff == 0) return; // Skip zero coefficients

    Polynomial temp = (Polynomial)malloc(sizeof(struct Node));
    temp->coeff = coeff;
    temp->pow = pow;

    Polynomial prev = head;
    Polynomial curr = head->next;

    // Traverse to find the correct sorted insertion point
    while (curr != head && curr->pow > pow) {
        prev = curr;
        curr = curr->next;
    }

    // If a term with the same power already exists, add the coefficients
    if (curr != head && curr->pow == pow) {
        curr->coeff += coeff;
        free(temp);
        // If coefficient becomes 0, remove the node
        if (curr->coeff == 0) {
            prev->next = curr->next;
            free(curr);
        }
    } else {
        // Insert the new node
        temp->next = curr;
        prev->next = temp;
    }
}

// Function to read polynomial parameters from user input
Polynomial readPolynomial() {
    Polynomial head = createHeaderNode();
    int numTerms, coeff, pow, i;

    printf("Enter the number of terms: ");
    scanf("%d", &numTerms);

    for (i = 0; i < numTerms; i++) {
        printf("Enter coefficient and power for term %d (e.g., 5 2): ", i + 1);
        scanf("%d %d", &coeff, &pow);
        insertTerm(head, coeff, pow);
    }
    return head;
}

// Function to represent and print the polynomial
void displayPolynomial(Polynomial head) {
    Polynomial temp = head->next;

    if (temp == head) {
        printf("0\n");
        return;
    }

    while (temp != head) {
        if (temp->coeff > 0 && temp != head->next) {
            printf(" + ");
        } else if (temp->coeff < 0) {
            printf(" - ");
        }

        int absCoeff = abs(temp->coeff);

        // Print coefficient if it's not 1, or if the power is 0
        if (absCoeff != 1 || temp->pow == 0) {
            printf("%d", absCoeff);
        }

        // Print variable and power
        if (temp->pow > 0) {
            printf("x");
            if (temp->pow > 1) {
                printf("^%d", temp->pow);
            }
        }

        temp = temp->next;
    }
    printf("\n");
}

// Function to compute the sum of POLY1 and POLY2 into POLYSUM
Polynomial addPolynomials(Polynomial poly1, Polynomial poly2) {
    Polynomial polySum = createHeaderNode();
    Polynomial p1 = poly1->next;
    Polynomial p2 = poly2->next;

    // Loop until both circular lists finish one full cycle back to their headers
    while (p1 != poly1 && p2 != poly2) {
        if (p1->pow > p2->pow) {
            insertTerm(polySum, p1->coeff, p1->pow);
            p1 = p1->next;
        } else if (p1->pow < p2->pow) {
            insertTerm(polySum, p2->coeff, p2->pow);
            p2 = p2->next;
        } else {
            // Powers are equal, sum the coefficients
            int sumCoeff = p1->coeff + p2->coeff;
            insertTerm(polySum, sumCoeff, p1->pow);
            p1 = p1->next;
            p2 = p2->next;
        }
    }

    // Append remaining terms of POLY1
    while (p1 != poly1) {
        insertTerm(polySum, p1->coeff, p1->pow);
        p1 = p1->next;
    }

    // Append remaining terms of POLY2
    while (p2 != poly2) {
        insertTerm(polySum, p2->coeff, p2->pow);
        p2 = p2->next;
    }

    return polySum;
}
