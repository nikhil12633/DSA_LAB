/* A University wants to manage student records effectively. Each student record contains USN, Name,
Semester (1-8), and Department. Choose suitable data structure (Singly Linked List/ Doubly Linked
List/Circular Linked Lists) and develop a menu-driven C program to manage these records with the
following operations:
a. Create a list of student records (choose any insertion method: beginning /end).
b. View all student records.
c. Display student records for a given semester.
d. Insert the new student in the list after the given student’s name.
e. Delete a student record (based on USN or Name)
 Note: For CIE Test and SEE, any ONE option from (c) to (e) may be asked along with options (a) & (b). */



 #include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for a Student Node
typedef struct Student {
    char usn[20];
    char name[50];
    int semester;
    char department[30];
    struct Student *next;
} Student;

Student *head = NULL;

// Helper function to create a new student node
Student* createNode() {
    Student *newNode = (Student*)malloc(sizeof(Student));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    printf("Enter USN: ");
    scanf("%s", newNode->usn);
    getchar(); // Clear newline buffer

    printf("Enter Name: ");
    fgets(newNode->name, sizeof(newNode->name), stdin);
    newNode->name[strcspn(newNode->name, "\n")] = '\0';

    do {
        printf("Enter Semester (1-8): ");
        scanf("%d", &newNode->semester);
        if (newNode->semester < 1 || newNode->semester > 8) {
            printf("Invalid semester! Please enter a value between 1 and 8.\n");
        }
    } while (newNode->semester < 1 || newNode->semester > 8);

    printf("Enter Department: ");
    scanf("%s", newNode->department);

    newNode->next = NULL;
    return newNode;
}

// (a) Create list / Insert at the end
void insertEnd() {
    Student *newNode = createNode();
    if (head == NULL) {
        head = newNode;
    } else {
        Student *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
    printf("Student record added successfully.\n");
}

// (b) View all student records
void displayAll() {
    if (head == NULL) {
        printf("\nNo student records found.\n");
        return;
    }

    Student *temp = head;
    printf("\n-----------------------------------------------------------------\n");
    printf("%-15s %-22s %-10s %-15s\n", "USN", "Name", "Semester", "Department");
    printf("-----------------------------------------------------------------\n");
    while (temp != NULL) {
        printf("%-15s %-22s %-10d %-15s\n", temp->usn, temp->name, temp->semester, temp->department);
        temp = temp->next;
    }
    printf("-----------------------------------------------------------------\n");
}

// (c) Display student records for a given semester
void displayBySemester() {
    if (head == NULL) {
        printf("\nNo student records found.\n");
        return;
    }

    int sem, found = 0;
    printf("Enter Semester to filter (1-8): ");
    scanf("%d", &sem);

    Student *temp = head;
    printf("\n--- Students in Semester %d ---\n", sem);
    while (temp != NULL) {
        if (temp->semester == sem) {
            printf("USN: %s | Name: %s | Dept: %s\n", temp->usn, temp->name, temp->department);
            found = 1;
        }
        temp = temp->next;
    }

    if (!found) {
        printf("No records found for Semester %d.\n", sem);
    }
}

// (d) Insert a new student after a given student's name
void insertAfterName() {
    if (head == NULL) {
        printf("\nList is empty. Cannot search for a student.\n");
        return;
    }

    char targetName[50];
    getchar(); // Clear newline buffer
    printf("Enter the existing student's Name after whom to insert: ");
    fgets(targetName, sizeof(targetName), stdin);
    targetName[strcspn(targetName, "\n")] = '\0';

    Student *temp = head;
    while (temp != NULL && strcasecmp(temp->name, targetName) != 0) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Student with name '%s' not found.\n", targetName);
        return;
    }

    printf("\nEnter details for the new student:\n");
    Student *newNode = createNode();
    newNode->next = temp->next;
    temp->next = newNode;
    printf("Record inserted successfully after %s.\n", temp->name);
}

// (e) Delete a student record based on USN or Name
void deleteRecord() {
    if (head == NULL) {
        printf("\nList is empty. Nothing to delete.\n");
        return;
    }

    int choice;
    char key[50];
    printf("Delete by: 1. USN   2. Name\nEnter choice: ");
    scanf("%d", &choice);
    getchar(); // Clear buffer

    if (choice == 1) {
        printf("Enter USN to delete: ");
    } else if (choice == 2) {
        printf("Enter Name to delete: ");
    } else {
        printf("Invalid choice!\n");
        return;
    }

    fgets(key, sizeof(key), stdin);
    key[strcspn(key, "\n")] = '\0';

    Student *temp = head, *prev = NULL;

    while (temp != NULL) {
        int match = (choice == 1) ? (strcasecmp(temp->usn, key) == 0)
                                  : (strcasecmp(temp->name, key) == 0);
        if (match) {
            if (prev == NULL) {
                head = temp->next; // Deleting the head node
            } else {
                prev->next = temp->next;
            }
            free(temp);
            printf("Student record deleted successfully.\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    printf("Record matching '%s' not found.\n", key);
}

int main() {
    int choice, n;

    while (1) {
        printf("\n=== University Student Management System ===\n");
        printf("1. Create Student List (Insert N records at End)\n");
        printf("2. Add a Single Student Record\n");
        printf("3. View All Student Records\n");
        printf("4. Display Records by Semester\n");
        printf("5. Insert New Student After a Given Name\n");
        printf("6. Delete Student Record (by USN or Name)\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("How many student records do you want to enter? ");
                scanf("%d", &n);
                for (int i = 0; i < n; i++) {
                    printf("\n--- Student %d ---\n", i + 1);
                    insertEnd();
                }
                break;
            case 2:
                insertEnd();
                break;
            case 3:
                displayAll();
                break;
            case 4:
                displayBySemester();
                break;
            case 5:
                insertAfterName();
                break;
            case 6:
                deleteRecord();
                break;
            case 7:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

