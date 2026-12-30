#include <iostream>
using namespace std;
struct Node
{
    int data;
    Node *next;
};
void append(Node *&head, int x)
{
    Node *fresh = new Node{x, nullptr};
    if (!head)
    {
        head = fresh;
        return;
    }
    Node *p = head;
    while (p->next)
        p = p->next;
    p->next = fresh;
}
bool removeFirst(Node *&head, int x)
{
    Node *p = head;
    Node *previous = nullptr;
    while (p && p->data != x)
    {
        previous = p;
        p = p->next;
    }
    if (!p)
        return false;
    if (previous)
        previous->next = p->next;
    else
        head = p->next;
    delete p;
    return true;
}
int main()
{
    Node *head = nullptr;
    for (int x : {10, 20, 30})
        append(head, x);
    removeFirst(head, 20); // Try 10, 30 and 99 too.
    for (Node *p = head; p; p = p->next)
        cout << p->data << " ";
    while (head)
        removeFirst(head, head->data);
}
