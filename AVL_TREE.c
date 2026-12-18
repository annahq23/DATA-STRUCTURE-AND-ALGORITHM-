
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

// Utility function to get the height of a node
int getHeight(Node *node) {
    return (node == NULL) ? 0 : node->height;
}

// Utility function to get the maximum of two integers
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Create a new AVL node
Node* createNode(int key) {
    Node *node = (Node*)malloc(sizeof(Node));
    if (node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    node->key = key;
    node->height = 1; // New node is initially added at leaf
    node->left = NULL;
    node->right = NULL;
    return node;
}

// Get balance factor of a node: height(left) - height(right)
int getBalanceFactor(Node *node) {
    if (node == NULL) {
        return 0;
    }
    return getHeight(node->left) - getHeight(node->right);
}

// Right rotation (used for Left-Left case)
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

// Left rotation (used for Right-Right case)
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

// Insert a key into the AVL tree and rebalance if needed
Node* insertNode(Node *node, int key) {
    // 1. Standard BST insertion
    if (node == NULL) {
        return createNode(key);
    }

    if (key < node->key) {
        node->left = insertNode(node->left, key);
    } else if (key > node->key) {
        node->right = insertNode(node->right, key);
    } else {
        // Duplicate keys are not allowed in standard BST/AVL
        return node;
    }

    // 2. Update height of this ancestor node
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    // 3. Check balance factor to see if this node became unbalanced
    int balance = getBalanceFactor(node);

    // 4. Rebalance if unbalanced

    // Left-Left (LL) Case
    if (balance > 1 && key < node->left->key) {
        return rightRotate(node);
    }

    // Right-Right (RR) Case
    if (balance < -1 && key > node->right->key) {
        return leftRotate(node);
    }

    // Left-Right (LR) Case
    if (balance > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // Right-Left (RL) Case
    if (balance < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Pre-order traversal to inspect tree structure and balance factors
void preOrder(Node *root) {
    if (root != NULL) {
        printf("%d (h=%d, bf=%d)  ", root->key, root->height, getBalanceFactor(root));
        preOrder(root->left);
        preOrder(root->right);
    }
}

// Free all allocated memory
void freeTree(Node *root) {
    if (root != NULL) {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main(void) {
    Node *root = NULL;
    int keys[] = {30, 20, 10, 25, 40, 50, 22};
    int n = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < n; i++) {
        printf("Inserting %d:\n", keys[i]);
        root = insertNode(root, keys[i]);
        printf("  Preorder: ");
        preOrder(root);
        printf("\n\n");
    }

    freeTree(root);
    return 0;
}
