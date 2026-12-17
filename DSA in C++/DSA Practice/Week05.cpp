#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

struct Node { int data; Node *prev, *next; };
int main() {
    Node a{10,nullptr,nullptr}, b{20,&a,nullptr}, c{30,&b,nullptr};
    a.next = &b;
    b.next = &c;
    b.prev->next = b.next;
    b.next->prev = b.prev;
    for (Node* p=&c; p; p=p->prev) cout << p->data << " ";
    cout << endl;
    c.next = &a;
    a.prev = &c;
    Node* head = &a;
    Node* p = head;
    do {
        cout << p->data << " ";
        p = p->next;
    } while (p != head);
}
