/* 6. Develop a Program in C for the following:

a. Create a Binary Tree (createTree) by inserting integer elements as keys entered by the user in level order.

b. Implement the following functions:

i. createTree() – Create a binary tree through key Insertions.

ii. preorder() – Display the elements using Preorder Traversal.

iii. inorder() – Display the elements using Inorder Traversal.

iv. postorder() – Display the elements using Postorder Traversal.

c. Develop a menu-driven interface with the following options:

i. Create Binary Tree.

ii. Display Preorder Traversal.

iii. Display Inorder Traversal.

iv. Display Postorder Traversal.

v. Exit.

*/
#include <stdio.h>
#include <stdlib.h>

// Structure for a Binary Tree Node
struct Node {
    int data;
    struct Node* left;
    struct Node* right;
};

// Function to allocate a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// i. Create a binary tree through level-order key insertions
struct Node* createTree() {
    int n, val;
    printf("Enter the number of nodes to insert: ");
    scanf("%d", &n);

    if (n <= 0) {
        return NULL;
    }

    // Queue array to store node pointers for level-order insertion
    struct Node** queue = (struct Node**)malloc(n * sizeof(struct Node*));
    int front = 0, rear = 0;

    printf("Enter key 1 (Root): ");
    scanf("%d", &val);
    struct Node* root = createNode(val);
    queue[rear++] = root;

    int count = 1;
    while (count < n) {
        struct Node* current = queue[front++];

        // Insert Left Child
        if (count < n) {
            printf("Enter key %d (Left child of %d): ", count + 1, current->data);
            scanf("%d", &val);
            current->left = createNode(val);
            queue[rear++] = current->left;
            count++;
        }

        // Insert Right Child
        if (count < n) {
            printf("Enter key %d (Right child of %d): ", count + 1, current->data);
            scanf("%d", &val);
            current->right = createNode(val);
            queue[rear++] = current->right;
            count++;
        }
    }

    free(queue);
    printf("Binary Tree created successfully!\n");
    return root;
}

// ii. Preorder Traversal (Root -> Left -> Right)
void preorder(struct Node* root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

// iii. Inorder Traversal (Left -> Root -> Right)
void inorder(struct Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

// iv. Postorder Traversal (Left -> Right -> Root)
void postorder(struct Node* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

// c. Menu-driven interface
int main() {
    struct Node* root = NULL;
    int choice;

    while (1) {
        printf("\n--- Binary Tree Menu ---\n");
        printf("1. Create Binary Tree\n");
        printf("2. Display Preorder Traversal\n");
        printf("3. Display Inorder Traversal\n");
        printf("4. Display Postorder Traversal\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                root = createTree();
                break;
            case 2:
                if (root == NULL) printf("Tree is empty!\n");
                else {
                    printf("Preorder Traversal: ");
                    preorder(root);
                    printf("\n");
                }
                break;
            case 3:
                if (root == NULL) printf("Tree is empty!\n");
                else {
                    printf("Inorder Traversal: ");
                    inorder(root);
                    printf("\n");
                }
                break;
            case 4:
                if (root == NULL) printf("Tree is empty!\n");
                else {
                    printf("Postorder Traversal: ");
                    postorder(root);
                    printf("\n");
                }
                break;
            case 5:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
