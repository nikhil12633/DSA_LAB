
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char title[100];
    char author[100];
    float price;
    int issued;
} Book;

Book *books = NULL;
int count = 0;

// Read an integer safely
int readInt(const char *message) {
    char line[100];
    int value;

    while (1) {
        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) != NULL &&
            sscanf(line, "%d", &value) == 1) {
            return value;
        }

        printf("Invalid input. Please enter a number.\n");
    }
}

// Read a floating-point value safely
float readFloat(const char *message) {
    char line[100];
    float value;

    while (1) {
        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) != NULL &&
            sscanf(line, "%f", &value) == 1) {
            return value;
        }

        printf("Invalid price. Please enter a valid number.\n");
    }
}

// Read a string, including spaces
void readString(const char *message, char str[], int size) {
    printf("%s", message);

    if (fgets(str, size, stdin) != NULL) {
        str[strcspn(str, "\n")] = '\0';
    }
}

// Find a book using its ID
int searchBook(int id) {
    for (int i = 0; i < count; i++) {
        if (books[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Add books
void addBooks(void) {
    int n = readInt("\nEnter number of books? ");

    if (n <= 0) {
        printf("Number of books must be positive.\n");
        return;
    }

    Book *temp = realloc(books, (count + n) * sizeof(Book));

    if (temp == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }

    books = temp;

    for (int i = 0; i < n; i++) {
        printf("\n");

        books[count].id = readInt("Enter Book ID: ");

        if (searchBook(books[count].id) != -1) {
            printf("Book ID already exists. Enter a different ID.\n");
            i--;
            continue;
        }

        readString("Enter Title: ",
                   books[count].title,
                   sizeof(books[count].title));

        readString("Enter Author: ",
                   books[count].author,
                   sizeof(books[count].author));

        books[count].price = readFloat("Enter Price: ");

        books[count].issued = 0;
        count++;
    }

    printf("\nBooks added successfully.\n");
}

// Display all books
void displayBooks(void) {
    if (count == 0) {
        printf("\nNo books available.\n");
        return;
    }

    printf("%-8s %-20s %-20s %-8s %s\n",
           "ID", "Title", "Author", "Price", "Status");

    printf("----------------------------------------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-8d %-20s %-20s %-8.2f %s\n",
               books[i].id,
               books[i].title,
               books[i].author,
               books[i].price,
               books[i].issued ? "Issued" : "Available");
    }
}


// Search for a book
void searchBooks(void) {
    int id = readInt("\nEnter Book ID to search: ");
    int index = searchBook(id);

    if (index == -1) {
        printf("Book not found.\n");
        return;
    }

    printf("\nBook Found:\n");
    printf("Book ID : %d\n", books[index].id);
    printf("Title   : %s\n", books[index].title);
    printf("Author  : %s\n", books[index].author);
    printf("Price   : %.2f\n", books[index].price);
    printf("Status  : %s\n",
           books[index].issued ? "Issued" : "Available");
}

// Issue a book
void issueBook(void) {
    int id = readInt("\nEnter Book ID to issue: ");
    int index = searchBook(id);

    if (index == -1) {
        printf("Book not found.\n");
    } else if (books[index].issued) {
        printf("Book is already issued.\n");
    } else {
        books[index].issued = 1;
        printf("Book issued successfully.\n");
    }
}

// Return a book
void returnBook(void) {
    int id = readInt("\nEnter Book ID to return: ");
    int index = searchBook(id);

    if (index == -1) {
        printf("Book not found.\n");
    } else if (!books[index].issued) {
        printf("Book was not issued.\n");
    } else {
        books[index].issued = 0;
        printf("Book returned successfully.\n");
    }
}

// Main function
int main(void) {
    int choice;

    while (1) {
        printf("\n--- LIBRARY MENU ---\n");
        printf("1. Add Books\n");
        printf("2. Display\n");
        printf("3. Search\n");
        printf("4. Issue\n");
        printf("5. Return\n");
        printf("6. Exit\n\n");

        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1:
                addBooks();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBooks();
                break;

            case 4:
                issueBook();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                printf("\nExiting program.\n");
                free(books);
                return 0;

            default:
                printf("\nInvalid choice. Please select 1 to 6.\n");
        }
    }
}

