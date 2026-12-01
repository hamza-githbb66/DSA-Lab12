
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>

using namespace std;

// Creating a node for the AVL tree
class Node {
public:
    int data;
    int height;
    Node* left;
    Node* right;

    Node(int val) {
        data = val;
        height = 1;
        left = right = NULL;
    }
};

// Returning stored height instead of calculating recursively
int getHeight(Node* root) {
    if (root == NULL) {
        return 0;
    }
    return root->height;
}

// Updating height using the tallest subtree
void updateHeight(Node* root) {
    root->height = 1 + max(getHeight(root->left),
                           getHeight(root->right));
}

// Calculating balance factor to check imbalance
int getBalance(Node* root) {
    if (root == NULL) {
        return 0;
    }

    return getHeight(root->left) - getHeight(root->right);
}

// Performing right rotation
Node* rightRotate(Node* root) {
    // Saving new root and inner subtree
    Node* newRoot = root->left;
    Node* subTree = newRoot->right;

    // Rearranging pointers
    root->left = subTree;
    newRoot->right = root;

    // Updating heights from bottom to top
    updateHeight(root);
    updateHeight(newRoot);

    return newRoot;
}

// Performing left rotation
Node* leftRotate(Node* root) {
    // Saving new root and inner subtree
    Node* newRoot = root->right;
    Node* subTree = newRoot->left;

    // Rearranging pointers
    root->right = subTree;
    newRoot->left = root;

    // Updating old root before new root
    updateHeight(root);
    updateHeight(newRoot);

    return newRoot;
}

// Rebalancing the tree whenever needed
Node* rebalance(Node* root) {
    if (root == NULL) {
        return NULL;
    }

    updateHeight(root);
    int bf = getBalance(root);

    // Handling LL case
    if (bf > 1 && getBalance(root->left) >= 0) {
        return rightRotate(root);
    }

    // Handling RR case
    if (bf < -1 && getBalance(root->right) <= 0) {
        return leftRotate(root);
    }

    // Handling LR case by straightening first
    if (bf > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Handling RL case by straightening first
    if (bf < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    // Returning existing root if already balanced
    return root;
}

// Inserting an element using BST rules
Node* insert(Node* root, int val) {
    if (root == NULL) {
        return new Node(val);
    }
    else if (root->data > val) {
        root->left = insert(root->left, val);
    }
    else if (root->data < val) {
        root->right = insert(root->right, val);
    }
    else {
        // Ignoring duplicate elements
        return root;
    }

    // Rebalancing while returning from recursion
    return rebalance(root);
}

// Printing tree structure using preorder traversal
void printTree(Node* root, string indent = "",
               string label = "") {
    if (root == NULL) {
        return;
    }

    cout << indent << label << root->data << endl;

    // Increasing indentation at each level
    printTree(root->left, indent + "    ", "L: ");
    printTree(root->right, indent + "    ", "R: ");
}

// Selecting k largest elements using reverse inorder
void topKMax(Node* root, int& k, vector<int>& result) {
    if (root == NULL || k <= 0) {
        return;
    }

    topKMax(root->right, k, result);

    // Checking k again after returning from recursion
    if (k <= 0) {
        return;
    }

    result.push_back(root->data);
    k--;

    topKMax(root->left, k, result);
}

// Selecting k smallest elements using inorder
void topKMin(Node* root, int& k, vector<int>& result) {
    if (root == NULL || k <= 0) {
        return;
    }

    topKMin(root->left, k, result);

    // Stopping when enough elements are selected
    if (k <= 0) {
        return;
    }

    result.push_back(root->data);
    k--;

    topKMin(root->right, k, result);
}

// Finding the leftmost node of a subtree
Node* findMin(Node* root) {
    while (root->left != NULL) {
        root = root->left;
    }

    return root;
}

// Deleting an element using BST deletion rules
Node* deleteNode(Node* root, int val) {
    if (root == NULL) {
        return NULL;
    }

    // Searching in the left subtree
    if (root->data > val) {
        root->left = deleteNode(root->left, val);
    }

    // Searching in the right subtree
    else if (root->data < val) {
        root->right = deleteNode(root->right, val);
    }

    // Performing deletion after finding the node
    else {
        // Handling no left child, including leaf nodes
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        // Handling no right child
        else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Handling two children
        else {
            // Finding inorder successor
            Node* succ = findMin(root->right);

            // Copying only the successor's value
            root->data = succ->data;

            // Deleting the original successor
            root->right = deleteNode(root->right, succ->data);
        }
    }

    // Rebalancing ancestors after deletion
    return rebalance(root);
}

// Freeing remaining nodes using postorder traversal
void clearTree(Node* root) {
    if (root == NULL) {
        return;
    }

    clearTree(root->left);
    clearTree(root->right);
    delete root;
}

int main() {
    Node* root = NULL;
    int n, val, k, choice;
    vector<int> result;

    // Taking number of elements
    cout << "Enter number of elements: ";

    if (!(cin >> n) || n <= 0) {
        cout << "Invalid number of elements." << endl;
        return 0;
    }

    // Inserting multiple elements
    for (int i = 0; i < n; i++) {
        cout << "\nEnter element: ";

        if (!(cin >> val)) {
            cout << "Invalid element." << endl;
            clearTree(root);
            return 0;
        }

        root = insert(root, val);

        cout << "Tree after inserting " << val << ":" << endl;
        printTree(root);
    }

    // Taking the value of k
    cout << "\nEnter value of k: ";

    if (!(cin >> k) || k <= 0) {
        cout << "Invalid value of k." << endl;
        clearTree(root);
        return 0;
    }

    // Displaying selection criteria
    cout << "\n1. Maximum" << endl;
    cout << "2. Minimum" << endl;
    cout << "3. Maximum Sum" << endl;
    cout << "Enter your choice: ";

    if (!(cin >> choice)) {
        cout << "Invalid choice." << endl;
        clearTree(root);
        return 0;
    }

    // Choosing the required traversal
    if (choice == 1 || choice == 3) {
        topKMax(root, k, result);
    }
    else if (choice == 2) {
        topKMin(root, k, result);
    }
    else {
        cout << "Invalid choice." << endl;
        clearTree(root);
        return 0;
    }

    // Printing selected elements
    cout << "\nTop K elements: ";

    for (int val : result) {
        cout << val << " ";
    }

    cout << endl;

    // Calculating sum of selected elements
    if (choice == 3) {
        long long sum = 0;

        for (int val : result) {
            sum += val;
        }

        cout << "Maximum Sum: " << sum << endl;
    }

    // Deleting selected elements one by one
    for (int val : result) {
        root = deleteNode(root, val);

        cout << "\nTree after deleting " << val << ":" << endl;

        if (root == NULL) {
            cout << "Tree is empty." << endl;
        }
        else {
            printTree(root);
        }
    }

    // Freeing remaining allocated memory
    clearTree(root);

    return 0;
}
