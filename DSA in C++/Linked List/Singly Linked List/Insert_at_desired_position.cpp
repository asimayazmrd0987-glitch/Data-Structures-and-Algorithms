// I poured my heart into writing this code! If it helps you even a little, please consider leaving a star on GitHub—your support truly means the world to me.
#include<iostream>
using namespace std;

class Node{

    public:
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = nullptr;
    }

};

void display(Node* head) {
     Node* temp = head;

    while(temp != nullptr) {

        cout<<temp->data<<"-> ";
        temp = temp->next;

    }
    cout<<"NULL";
}

// Valid positions run from 1 to length + 1.
bool insertAtdesired(Node*& head, int val, int position) {
    if (position < 1) return false;
    if (position == 1) {
        Node* node = new Node(val);
        node->next = head;
        head = node;
        return true;
    }

    Node* previous = head;
    for (int i = 1; i < position - 1 && previous; i++)
        previous = previous->next;
    if (!previous) return false;

    Node* node = new Node(val);
    node->next = previous->next; // Keep the rest of the list.
    previous->next = node;
    return true;
}

int main() {

    Node* first = new Node(100);
    Node* second = new Node(200);
    Node* third = new Node(300);

    first->next = second;
    second->next = third;
    third->next = nullptr;

    cout<<"Before Insertion :";
    display(first);
    cout<<endl;

    cout<<"After Insertion :";
    insertAtdesired(first, 99, 4);
    display(first);
    while (first) {
        Node* old = first;
        first = first->next;
        delete old;
    }
    return 0;
}
// Before Insertion :100-> 200-> 300-> NULL
// After Insertion :100-> 200-> 300-> 99-> NULL
