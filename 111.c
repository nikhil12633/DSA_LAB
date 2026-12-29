/*Develop a C program by selecting suitable data structure to manage hierarchical data/information having
keys (numeric). The program shall provide appropriate operations such as insertion of information,
traversal (display of all information), quick search for information based on the key. Demonstrate the
solution using relevant test cases.*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure representing a node in the hierarchical AVL Tree
typedef struct Node {
    int key;                // Numeric key (e.g., Employee ID, Category ID)
    char info[100];         // Associated information/data
    struct Node *left;
    struct Node *right;
    int height;
} Node;

// Utility function to get the height of a node
int getHeight(Node *n) {
    return (n == NULL) ? 0 : n->height;
}

// Utility function to get the maximum of two integers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Create a new node with a numeric key and information
Node* createNode(int key, const char *info) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->key = key;
    strncpy(node->info, info, sizeof(node->info) - 1);
    node->info[sizeof(node->info) - 1] = '\0';
    node->left = NULL;
    node->right = NULL;
    node->height = 1; // New node is initially added at leaf
    return node;
}

// Right rotate subtree rooted with y
Node* rightRotate(Node *y) {
    Node *x = y->left;
    Node *T2 = x->right;

    // Perform rotation
    x->right = y;
    y->left = T2;

    // Update heights
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x; // New root
}

// Left rotate subtree rooted with x
Node* leftRotate(Node *x) {
    Node *y = x->right;
    Node *T2 = y->left;

    // Perform rotation
    y->left = x;
    x->right = T2;

    // Update heights
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y; // New root
}

// Get balance factor of node n
int getBalance(Node *n) {
    return (n == NULL) ? 0 : getHeight(n->left) - getHeight(n->right);
}

// 1. Insertion Operation (Self-balancing)
Node* insert(Node *node, int key, const char *info) {
    // Standard BST insertion
    if (node == NULL)
        return createNode(key, info);

    if (key < node->key)
        node->left = insert(node->left, key, info);
    else if (key > node->key)
        node->right = insert(node->right, key, info);
    else {
        // Update info if duplicate key is inserted
        strncpy(node->info, info, sizeof(node->info) - 1);
        return node;
    }

    // Update height of this ancestor node
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    // Get balance factor to check if node became unbalanced
    int balance = getBalance(node);

    // Left Left Case
    if (balance > 1 && key < node->left->key)
        return rightRotate(node);

    // Right Right Case
    if (balance < -1 && key > node->right->key)
        return leftRotate(node);

    // Left Right Case
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right Left Case
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// 2. Traversal Operation (In-order displays sorted hierarchy)
void inOrderTraversal(Node *root) {
    if (root != NULL) {
        inOrderTraversal(root->left);
        printf("Key: %-5d | Info: %s\n", root->key, root->info);
        inOrderTraversal(root->right);
    }
}

// Visual Hierarchical Structure Display (Pre-order with indentation)
void displayHierarchy(Node *root, int level) {
    if (root == NULL) return;
    for (int i = 0; i < level; i++) printf("    ");
    printf("|-- [%d] %s\n", root->key, root->info);
    displayHierarchy(root->left, level + 1);
    displayHierarchy(root->right, level + 1);
}

// 3. Quick Search Operation based on numeric key
Node* search(Node *root, int key) {
    if (root == NULL || root->key == key)
        return root;

    if (key < root->key)
        return search(root->left, key);

    return search(root->right, key);
}

// Free allocated memory
void freeTree(Node *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

// Demonstration with Test Cases
int main() {
    Node *root = NULL;

    printf("=== TEST CASE 1: Sequential Insertion (Testing Auto-Balancing) ===\n");
    // Inserting sorted keys would normally skew a basic BST, but AVL balances it
    root = insert(root, 10, "Root Division - Operations");
    root = insert(root, 20, "Engineering Department");
    root = insert(root, 30, "Manufacturing Unit");
    root = insert(root, 40, "Quality Assurance");
    root = insert(root, 50, "Logistics & Supply");
    root = insert(root, 25, "R&D Sub-unit");
    printf("Inserted 6 records successfully.\n\n");

    printf("=== TEST CASE 2: Hierarchical Structure Display ===\n");
    displayHierarchy(root, 0);
    printf("\n");

    printf("=== TEST CASE 3: In-Order Traversal (Sorted Display) ===\n");
    inOrderTraversal(root);
    printf("\n");

    printf("=== TEST CASE 4: Quick Search (Existing Key) ===\n");
    int searchKey1 = 25;
    Node *found = search(root, searchKey1);
    if (found != NULL)
        printf("Search [%d] -> FOUND: %s\n\n", searchKey1, found->info);
    else
        printf("Search [%d] -> NOT FOUND\n\n", searchKey1);

    printf("=== TEST CASE 5: Quick Search (Non-Existent Key) ===\n");
    int searchKey2 = 99;
    found = search(root, searchKey2);
    if (found != NULL)
        printf("Search [%d] -> FOUND: %s\n\n", searchKey2, found->info);
    else
        printf("Search [%d] -> NOT FOUND (Record does not exist)\n\n", searchKey2);

    freeTree(root);
    return 0;
}
