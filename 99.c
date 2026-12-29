/* 3. A manufacturing unit needs a system (repository) to manage machine parts used in assembly. Each part has:
• Part Number (alphanumeric, e.g., "P1001", "BOLT23") • Part Name (e.g., "Bolt", "Wheel") • Model Number (e.g., "M2024", "X100")
• Description (e.g., "Stainless steel ")

Develop a C program to implement the following three operations.
a. Add a new part to the inventory/repository  b. Remove an obsolete part (by part number or model number)
c. Search and display part details (by part number or model number)
All three operations happen frequently without any order. Choose suitable data structure that results in the best performance. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 101 // Prime number to reduce collisions

// Core structure representing a machine part
typedef struct Part {
    char partNumber[32];
    char partName[64];
    char modelNumber[32];
    char description[128];
} Part;

// Node structure for hash table chaining
typedef struct HashNode {
    Part *part;
    struct HashNode *next;
} HashNode;

// Dual hash tables for O(1) lookup by either key
HashNode *partNumTable[TABLE_SIZE] = {NULL};
HashNode *modelNumTable[TABLE_SIZE] = {NULL};

// djb2 string hash function
unsigned int hash(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % TABLE_SIZE;
}

// Helper to insert a Part pointer into a specific hash table
void insertNode(HashNode *table[], const char *key, Part *part) {
    unsigned int idx = hash(key);
    HashNode *newNode = (HashNode *)malloc(sizeof(HashNode));
    newNode->part = part;
    newNode->next = table[idx];
    table[idx] = newNode;
}

// Helper to remove a specific Part pointer from a hash table
void removeNodeByPointer(HashNode *table[], const char *key, Part *targetPart) {
    unsigned int idx = hash(key);
    HashNode *curr = table[idx];
    HashNode *prev = NULL;

    while (curr != NULL) {
        if (curr->part == targetPart) {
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

// (a) Add a new part to the repository
void addPart(const char *pNum, const char *pName, const char *mNum, const char *desc) {
    // Check if Part Number already exists (assuming Part Number is unique)
    unsigned int idx = hash(pNum);
    HashNode *curr = partNumTable[idx];
    while (curr != NULL) {
        if (strcmp(curr->part->partNumber, pNum) == 0) {
            printf("Error: Part Number '%s' already exists.\n", pNum);
            return;
        }
        curr = curr->next;
    }

    // Allocate memory for the part once
    Part *newPart = (Part *)malloc(sizeof(Part));
    strcpy(newPart->partNumber, pNum);
    strcpy(newPart->partName, pName);
    strcpy(newPart->modelNumber, mNum);
    strcpy(newPart->description, desc);

    // Index in both hash tables
    insertNode(partNumTable, pNum, newPart);
    insertNode(modelNumTable, mNum, newPart);

    printf("Added: [%s] %s (Model: %s)\n", pNum, pName, mNum);
}

// (b) Remove an obsolete part by Part Number OR Model Number
void removePart(const char *query, int byModel) {
    HashNode **primaryTable = byModel ? modelNumTable : partNumTable;
    unsigned int idx = hash(query);
    HashNode *curr = primaryTable[idx];
    int removedCount = 0;

    while (curr != NULL) {
        HashNode *nextNode = curr->next; // Save next pointer before freeing
        Part *p = curr->part;
        int match = byModel ? (strcmp(p->modelNumber, query) == 0)
                            : (strcmp(p->partNumber, query) == 0);

        if (match) {
            printf("Removing: [%s] %s (Model: %s)\n", p->partNumber, p->partName, p->modelNumber);
            // Remove from both hash tables and free the shared Part struct
            removeNodeByPointer(partNumTable, p->partNumber, p);
            removeNodeByPointer(modelNumTable, p->modelNumber, p);
            free(p);
            removedCount++;
        }
        curr = nextNode;
    }

    if (removedCount == 0) {
        printf("No parts found matching '%s' for removal.\n", query);
    }
}

// (c) Search and display part details by Part Number OR Model Number
void searchPart(const char *query, int byModel) {
    HashNode **table = byModel ? modelNumTable : partNumTable;
    unsigned int idx = hash(query);
    HashNode *curr = table[idx];
    int found = 0;

    printf("\n--- Search Results for '%s' (%s) ---\n", query, byModel ? "Model Number" : "Part Number");
    while (curr != NULL) {
        Part *p = curr->part;
        int match = byModel ? (strcmp(p->modelNumber, query) == 0)
                            : (strcmp(p->partNumber, query) == 0);

        if (match) {
            printf("Part Number : %s\n", p->partNumber);
            printf("Part Name   : %s\n", p->partName);
            printf("Model Number: %s\n", p->modelNumber);
            printf("Description : %s\n", p->description);
            printf("----------------------------------------\n");
            found = 1;
        }
        curr = curr->next;
    }

    if (!found) {
        printf("No matching part found.\n----------------------------------------\n");
    }
}

int main() {
    int choice, searchType;
    char pNum[32], pName[64], mNum[32], desc[128], query[32];

    while (1) {
        printf("\n1. Add Part\n2. Remove Obsolete Part\n3. Search Part\n4. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) break;
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter Part Number: ");
                fgets(pNum, sizeof(pNum), stdin); pNum[strcspn(pNum, "\n")] = 0;
                printf("Enter Part Name: ");
                fgets(pName, sizeof(pName), stdin); pName[strcspn(pName, "\n")] = 0;
                printf("Enter Model Number: ");
                fgets(mNum, sizeof(mNum), stdin); mNum[strcspn(mNum, "\n")] = 0;
                printf("Enter Description: ");
                fgets(desc, sizeof(desc), stdin); desc[strcspn(desc, "\n")] = 0;
                addPart(pNum, pName, mNum, desc);
                break;

            case 2:
                printf("Remove by (0 = Part Number, 1 = Model Number): ");
                scanf("%d", &searchType); getchar();
                printf("Enter Number to remove: ");
                fgets(query, sizeof(query), stdin); query[strcspn(query, "\n")] = 0;
                removePart(query, searchType);
                break;

            case 3:
                printf("Search by (0 = Part Number, 1 = Model Number): ");
                scanf("%d", &searchType); getchar();
                printf("Enter Number to search: ");
                fgets(query, sizeof(query), stdin); query[strcspn(query, "\n")] = 0;
                searchPart(query, searchType);
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}
