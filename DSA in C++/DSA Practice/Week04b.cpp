#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

struct Node { int data; Node* next; };
void pushFront(Node*& head, int x) {
    Node* fresh = new Node{x,head};
    head = fresh;
}
void erase(Node*& head, int key) {
    Node* prev = nullptr;
    Node* cur = head;
    while (cur && cur->data != key) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) return;
    if (prev) prev->next = cur->next;
    else head = cur->next;
    delete cur;
}
int main() {
    Node* head = nullptr;
    for (int x : {30,20,10}) pushFront(head,x);
    erase(head,20);
    for (Node* p=head; p; p=p->next) cout << p->data << " ";
    while (head) erase(head,head->data);
}
