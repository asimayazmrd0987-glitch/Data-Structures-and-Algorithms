#include <iostream>
using namespace std;

// A node in the BST
struct Node {
    int data;
    Node* left;   // smaller values go left
    Node* right;  // larger values go right

    Node(int value) {
        data = value;
        left = right = nullptr;
    }
};

// Insert a value into the BST
Node* insert(Node* root, int value) {
    // Found the right spot — create a new node here
    if (root == nullptr) {
        return new Node(value);
    }

    if (value < root->data) {
        root->left = insert(root->left, value);   // go left
    } else if (value > root->data) {
        root->right = insert(root->right, value); // go right
    }
    // equal values are ignored (no duplicates)

    return root;
}

// Search for a value — returns true if found
bool search(Node* root, int value) {
    if (root == nullptr) return false;        // not found

    if (root->data == value) return true;     // found!
    if (value < root->data)
        return search(root->left, value);     // go left
    else
        return search(root->right, value);    // go right
}

// In-order traversal: Left -> Root -> Right (prints values in sorted order)
void inorder(Node* root) {
    if (root == nullptr) return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

// Find the node with the smallest value (leftmost node)
Node* findMin(Node* root) {
    while (root->left != nullptr)
        root = root->left;
    return root;
}

// Delete a value from the BST
Node* remove(Node* root, int value) {
    if (root == nullptr) return nullptr;   // value not found

    if (value < root->data) {
        root->left = remove(root->left, value);
    } else if (value > root->data) {
        root->right = remove(root->right, value);
    } else {
        // Found the node to delete — three cases:

        // Case 1: no children — just delete it
        if (root->left == nullptr && root->right == nullptr) {
            delete root;
            return nullptr;
        }

        // Case 2: one child — replace node with its child
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        // Case 3: two children — replace with in-order successor
        // (smallest value in the right subtree)
        Node* temp = findMin(root->right);
        root->data = temp->data;                 // copy successor's value
        root->right = remove(root->right, temp->data); // delete successor
    }
    return root;
}

int main() {
    Node* root = nullptr;

    // Insert some values
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    // Print in sorted order
    cout << "In-order: ";
    inorder(root);   // Output: 20 30 40 50 60 70 80
    cout << endl;

    // Search
    cout << "Is 40 in tree? " << (search(root, 40) ? "Yes" : "No") << endl;
    cout << "Is 90 in tree? " << (search(root, 90) ? "Yes" : "No") << endl;

    // Delete
    root = remove(root, 50);
    cout << "After deleting 50: ";
    inorder(root);   // Output: 20 30 40 60 70 80
    cout << endl;

    return 0;
}