#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

struct Node { int x; Node* next; };
void push(Node*& top, int x) {
    top = new Node{x,top};
}
void enqueue(Node*& front, Node*& rear, int x) {
    Node* p = new Node{x,nullptr};
    if (rear) rear->next = p;
    else front = p;
    rear = p;
}
bool pop(Node*& head, int& x) {
    if (!head) return false;
    Node* old = head;
    x = old->x;
    head = old->next;
    delete old;
    return true;
}
bool dequeue(Node*& front, Node*& rear, int& x) {
    if (!pop(front,x)) return false;
    if (!front) rear = nullptr;
    return true;
}
int main() {
    Node *top=nullptr, *front=nullptr, *rear=nullptr;
    int x;
    for (int v : {10,20,30}) { push(top,v); enqueue(front,rear,v); }
    while (pop(top,x)) cout << x << " ";
    cout << endl;
    while (dequeue(front,rear,x)) cout << x << " ";
}
