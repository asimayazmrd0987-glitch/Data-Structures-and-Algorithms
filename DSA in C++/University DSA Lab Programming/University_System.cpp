
#include <iostream>
using namespace std;

struct Node
{
    int rollNo;
    string name;
    int marks;

    Node* left;
    Node* right;
};

Node* createNode(int roll, string n, int m)
{
    Node* newNode = new Node;

    newNode->rollNo = roll;
    newNode->name = n;
    newNode->marks = m;

    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

Node* insert(Node* root, int roll, string n, int m)
{
    if (root == NULL)
        return createNode(roll, n, m);

    if (roll < root->rollNo)
        root->left = insert(root->left, roll, n, m);

    else if (roll > root->rollNo)
        root->right = insert(root->right, roll, n, m);

    else
        cout << "Duplicate roll number!" << endl;

    return root;
}

Node* search(Node* root, int roll)
{
    if (root == NULL || root->rollNo == roll)
        return root;

    if (roll < root->rollNo)
        return search(root->left, roll);

    return search(root->right, roll);
}

Node* findMin(Node* root)
{
    while (root->left != NULL)
        root = root->left;

    return root;
}

Node* deleteNode(Node* root, int roll)
{
    if (root == NULL)
        return NULL;

    if (roll < root->rollNo)
        root->left = deleteNode(root->left, roll);

    else if (roll > root->rollNo)
        root->right = deleteNode(root->right, roll);

    else
    {
        if (root->left == NULL && root->right == NULL)
        {
            delete root;
            return NULL;
        }

        else if (root->left == NULL)
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        else if (root->right == NULL)
        {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = findMin(root->right);

        root->rollNo = temp->rollNo;
        root->name = temp->name;
        root->marks = temp->marks;

        root->right = deleteNode(root->right, temp->rollNo);
    }

    return root;
}

void update(Node* root, int roll, string newName, int newMarks)
{
    Node* student = search(root, roll);

    if (student == NULL)
        cout << "Student not found!" << endl;

    else
    {
        student->name = newName;
        student->marks = newMarks;

        cout << "Record updated successfully!" << endl;
    }
}

void inorder(Node* root)
{
    if (root == NULL)
        return;

    inorder(root->left);

    cout << "Roll No: " << root->rollNo
         << ", Name: " << root->name
         << ", Marks: " << root->marks << endl;

    inorder(root->right);
}

int main()
{
    Node* root = NULL;

    root = insert(root, 50, "Ali", 85);
    root = insert(root, 30, "Sara", 90);
    root = insert(root, 70, "Hamza", 78);
    root = insert(root, 20, "Ayesha", 88);
    root = insert(root, 40, "Bilal", 75);

    cout << "All Student Records:" << endl;
    inorder(root);

    cout << "\nSearching Roll No 30:" << endl;

    Node* student = search(root, 30);

    if (student != NULL)
        cout << student->name << " found!" << endl;
    else
        cout << "Student not found!" << endl;

    cout << "\nUpdating Roll No 30:" << endl;
    update(root, 30, "Sara Ahmed", 95);

    cout << "\nDeleting Roll No 70:" << endl;
    root = deleteNode(root, 70);

    cout << "\nFinal Student Records:" << endl;
    inorder(root);

    return 0;
}
