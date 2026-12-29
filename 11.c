 /*Develop a Program in C for the following:
	a. Define a record (structure) titled Book with the following fields:
		Book_ID, Title, Author, Price, Availability Status (Available/Issued).
	b. Dynamically allocate memory to store the details of N books, where N is entered by the user.
	c. Implement the following functions:
		i. create()  To allocate memory and read the details of N books and store
			them in the allocated memory.
		ii. display()  To display the details of all books available in the library.
		iii. search()  To search for a book using Book ID and display the book
			details if found.
		iv. issueBook()  To issue a book by updating its availability status and
			display an appropriate message.
		v. returnBook()  To return an issued book by updating its availability
			status and display an appropriate message.
	d. Build a menu-driven interface with the following options:
		i. Add Book Records.
		ii. Display all Book Records.
		iii. Search Book by Book ID.
		iv. Issue a Book.
		v. Return a Book.
		vi. Exit.*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char *title, *author;
    float price;
    int status;              /* 0-Issued, 1-Available */
} Book;

Book **b = NULL;
int n = 0;

void create()
{
    int i, s;
    char t[100], a[100];

    printf("Enter number of books: ");
    scanf("%d",&n);

b = (Book **)calloc(n, sizeof(Book *));

    for(i=0;i<n;i++) {
        b[i] = (Book *)malloc(sizeof(Book));

        printf("\nBook %d\nID: ",i+1);
        scanf("%d",&b[i]->id);

        printf("Title: ");
        scanf(" %[^\n]",t);

        printf("Author: ");
        scanf(" %[^\n]",a);

        printf("Price: ");
        scanf("%f",&b[i]->price);

        printf("Status (0-Issued, 1-Available): ");
        scanf("%d",&s);

        b[i]->title = (char *)malloc(strlen(t) + 1);
b[i]->author = (char *)malloc(strlen(a) + 1);

        strcpy(b[i]->title,t);
        strcpy(b[i]->author,a);
        b[i]->status = s;
    }
}

void display()
{
    int i;

    if(!b) {
        printf("No records!\n");
        return;
    }

    printf("\nID\tTitle\t\tAuthor\t\tPrice\tStatus\n");

    for(i=0;i<n;i++)
        printf("%d\t%-15s %-15s %.2f\t%s\n",
            b[i]->id,b[i]->title,b[i]->author,b[i]->price,
            b[i]->status ? "Available" : "Issued");
}

void search()
{
    int id,i;

    printf("Enter Book ID: ");
    scanf("%d",&id);

    for(i=0;i<n;i++)
        if(b[i]->id == id) {
            printf("\nID: %d\nTitle: %s\nAuthor: %s\nPrice: %.2f\nStatus: %s\n",
                b[i]->id,b[i]->title,b[i]->author,b[i]->price,
                b[i]->status ? "Available" : "Issued");
            return;
        }

    printf("Book not found!\n");
}

void issueBook()
{
    int id,i;

    printf("Enter Book ID: ");
    scanf("%d",&id);

    for(i=0;i<n;i++)
        if(b[i]->id == id) {
            if(b[i]->status) {
                b[i]->status=0;
                printf("Book issued successfully!\n");
            } else
                printf("Book already issued!\n");
            return;
        }

    printf("Book not found!\n");
}

void returnBook()
{
    int id,i;

    printf("Enter Book ID: ");
    scanf("%d",&id);

    for(i=0;i<n;i++)
        if(b[i]->id == id) {
            if(!b[i]->status) {
                b[i]->status=1;
                printf("Book returned successfully!\n");
            } else
                printf("Book is already available!\n");
            return;
        }

    printf("Book not found!\n");
}

int main()
{
    int ch,i;

    while(1) {
        printf("\n1.Add Books\n2.Display\n3.Search\n4.Issue\n5.Return\n6.Exit\n");
        printf("Enter choice: ");
        scanf("%d",&ch);

        switch(ch) {
            case 1: create(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;

            case 6:
                for(i=0;i<n;i++) {
                    free(b[i]->title);
                    free(b[i]->author);
                    free(b[i]);
                }
                free(b);
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
