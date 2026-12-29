/* Develop a C program to store employee records having fields: emp-no, name, designation, department)
using suitable Indexing mechanism. The program shall support record management operations such adding
new employee, search for employee details based on emp-no, remove employee record based on emp-no,
and display employee records based on department. Demonstrate the correctness of the implementation
using appropriate test cases. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 53 // Prime number for better hash distribution

// Core Employee Record

typedef struct Employee {
    int emp_no;
    char name[50];
    char designation[50];
    char department[50];
} Employee;

// Index Node (Used by both Primary and Secondary Indexes)
typedef struct IndexNode {
    Employee *emp;
    struct IndexNode *next;
} IndexNode;

// Primary Index: Hashed by emp_no (Unique Key)
IndexNode *primaryIndex[TABLE_SIZE] = {NULL};

// Secondary Index: Hashed by department (Non-Unique Key)
IndexNode *deptIndex[TABLE_SIZE] = {NULL};

// Hash function for integer keys (emp_no)
unsigned int hashInt(int key) {
    return (unsigned int)key % TABLE_SIZE;
}

// Hash function for string keys (department) - djb2 algorithm
unsigned int hashStr(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % TABLE_SIZE;
}

// Helper: Insert an Employee pointer into an index bucket
void insertIntoIndex(IndexNode *table[], unsigned int idx, Employee *emp) {
    IndexNode *newNode = (IndexNode *)malloc(sizeof(IndexNode));
    if (newNode == NULL) return; // Good practice: check for allocation failure

    newNode->emp = emp;
    newNode->next = table[idx];
    table[idx] = newNode;
}

// Helper: Remove a specific Employee pointer from an index bucket
void removeFromIndex(IndexNode **table, unsigned int idx, Employee *targetEmp) {
    IndexNode *curr = table[idx];
    IndexNode *prev = NULL;

    while (curr != NULL) {
        if (curr->emp == targetEmp) {
            if (prev == NULL) {
                table[idx] = curr->next;
            } else {
                prev->next = curr->next;
            }
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}


// 1. Add a new employee record and update both indexes
void addEmployee(int emp_no, const char *name, const char *designation, const char *department) {
    unsigned int pIdx = hashInt(emp_no);

    // Ensure emp_no is unique
    IndexNode *curr = primaryIndex[pIdx];
    while (curr != NULL) {
        if (curr->emp->emp_no == emp_no) {
            printf("[ERROR] Employee No %d already exists!\n", emp_no);
            return;
        }
        curr = curr->next;
    }

    // Allocate memory for the employee record
      Employee *newEmp = (Employee *)malloc(sizeof(Employee));
if (newEmp == NULL) {
    printf("[ERROR] Memory allocation failed.\n");
    return;
}

newEmp->emp_no = emp_no;

strncpy(newEmp->name, name, sizeof(newEmp->name) - 1);
newEmp->name[sizeof(newEmp->name) - 1] = '\0';

strncpy(newEmp->designation, designation, sizeof(newEmp->designation) - 1);
newEmp->designation[sizeof(newEmp->designation) - 1] = '\0';

strncpy(newEmp->department, department, sizeof(newEmp->department) - 1);
newEmp->department[sizeof(newEmp->department) - 1] = '\0';


    // Update Primary Index (by emp_no)
    insertIntoIndex(primaryIndex, pIdx, newEmp);

    // Update Secondary Index (by department)
    unsigned int dIdx = hashStr(department);
    insertIntoIndex(deptIndex, dIdx, newEmp);

    printf("[ADDED] ID: %d | Name: %-15s | Dept: %s\n", emp_no, name, department);
}

// 2. Search for employee details using Primary Index (emp_no)
void searchByEmpNo(int emp_no) {
    unsigned int pIdx = hashInt(emp_no);
    IndexNode *curr = primaryIndex[pIdx];

    while (curr != NULL) {
        if (curr->emp->emp_no == emp_no) {
            printf("  -> FOUND: [ID: %d] %s | %s | Dept: %s\n",
                   curr->emp->emp_no, curr->emp->name,
                   curr->emp->designation, curr->emp->department);
            return;
        }
        curr = curr->next;
    }
    printf("  -> NOT FOUND: No employee record with ID %d.\n", emp_no);
}

// 3. Remove employee record based on emp_no and clean up both indexes
void removeEmployee(int emp_no) {
    unsigned int pIdx = hashInt(emp_no);
    IndexNode *curr = primaryIndex[pIdx];

    while (curr != NULL) {
        if (curr->emp->emp_no == emp_no) {
            Employee *target = curr->emp;
            unsigned int dIdx = hashStr(target->department);

            printf("[REMOVED] ID: %d (%s - %s)\n", target->emp_no, target->name, target->department);

            // Remove pointers from both Primary and Secondary Indexes
            removeFromIndex(primaryIndex, pIdx, target);
            removeFromIndex(deptIndex, dIdx, target);

            // Free the actual employee record
            free(target);
            return;
        }
        curr = curr->next;
    }
    printf("[ERROR] Cannot remove: Employee ID %d does not exist.\n", emp_no);
}

// 4. Display all employees in a department using Secondary Index
void displayByDepartment(const char *department) {
    unsigned int dIdx = hashStr(department);
    IndexNode *curr = deptIndex[dIdx];
    int count = 0;

    printf("\n--- Employees in Department: %s ---\n", department);
    while (curr != NULL) {
        // Verify exact department string match to handle hash collisions
        if (strcmp(curr->emp->department, department) == 0) {
            printf("  ID: %-5d | Name: %-15s | Designation: %s\n",
                   curr->emp->emp_no, curr->emp->name, curr->emp->designation);
            count++;
        }
        curr = curr->next;
    }

    if (count == 0) {
        printf("  (No employees found in this department)\n");
    }
    printf("-----------------------------------------\n");
}

// Free all remaining allocated memory
void cleanupAll() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        IndexNode *curr = primaryIndex[i];
        while (curr != NULL) {
            IndexNode *temp = curr;
            curr = curr->next;
            free(temp->emp);
            free(temp);
        }
        IndexNode *dCurr = deptIndex[i];
        while (dCurr != NULL) {
            IndexNode *temp = dCurr;
            dCurr = dCurr->next;
            free(temp);
        }
    }
}

// Demonstration with Test Cases
int main() {
    printf("=== TEST CASE 1: Adding Employee Records ===\n");
    addEmployee(101, "Aarav Sharma", "Software Engineer", "Engineering");
    addEmployee(102, "Priya Nair", "Systems Architect", "Engineering");
    addEmployee(103, "Rohan Verma", "HR Manager", "Human Resources");
    addEmployee(104, "Ananya Iyer", "QA Lead", "Engineering");
    addEmployee(105, "Vikram Rao", "Financial Analyst", "Finance");
    // Duplicate ID check
    addEmployee(101, "Duplicate User", "Intern", "Finance");

    printf("\n=== TEST CASE 2: Search by Employee Number (Primary Index) ===\n");
    searchByEmpNo(102); // Existing record
    searchByEmpNo(999); // Non-existent record

    printf("\n=== TEST CASE 3: Display by Department (Secondary Index) ===\n");
    displayByDepartment("Engineering");
    displayByDepartment("Human Resources");
    displayByDepartment("Marketing"); // Empty department

    printf("\n=== TEST CASE 4: Remove Employee & Verify Index Consistency ===\n");
    removeEmployee(102); // Remove Priya Nair from Engineering
    removeEmployee(999); // Attempt to remove non-existent ID

    printf("\nVerifying Search & Department Display after removal of ID 102:\n");
    searchByEmpNo(102);
    displayByDepartment("Engineering");

    cleanupAll();
    return 0;
}
