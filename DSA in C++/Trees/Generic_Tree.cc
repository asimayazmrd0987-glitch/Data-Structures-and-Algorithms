
#include <iostream>
#include <vector>
using namespace std;

struct Node {
    int data;
    vector<Node*> children;

    Node(int value) {
        data = value;
    }
};

int main() {

    // Create root
    Node* root = new Node(1);

    // Create children of root
    Node* node2 = new Node(2);
    Node* node3 = new Node(3);
    Node* node4 = new Node(4);

    root->children.push_back(node2);
    root->children.push_back(node3);
    root->children.push_back(node4);

    // Create children of node2
    node2->children.push_back(new Node(5));
    node2->children.push_back(new Node(6));

    cout << "Root: " << root->data << endl;
    cout << "Children of root: ";
    for (Node* child : root->children) {
        cout << child->data << " ";
    }
    cout << endl;
    cout << "Generic Tree created successfully!" << endl;
    return 0;
}
