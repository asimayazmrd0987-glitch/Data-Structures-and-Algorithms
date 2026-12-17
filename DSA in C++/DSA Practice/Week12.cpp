#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

struct Node { int x,h; Node *l,*r; };
int height(Node* p) { return p ? p->h : 0; }
void update(Node* p) { p->h=1+max(height(p->l),height(p->r)); }
Node* rotateRight(Node* p) {
    Node* q=p->l;
    p->l=q->r;
    q->r=p;
    update(p);
    update(q);
    return q;
}
Node* rotateLeft(Node* p) {
    Node* q=p->r;
    p->r=q->l;
    q->l=p;
    update(p);
    update(q);
    return q;
}
Node* add(Node* p,int x) {
    if (!p) return new Node{x,1,nullptr,nullptr};
    if (x<p->x) p->l=add(p->l,x);
    else if (x>p->x) p->r=add(p->r,x);
    else return p;
    update(p);
    int b=height(p->l)-height(p->r);
    if (b>1) {
        if (x>p->l->x) p->l=rotateLeft(p->l);
        return rotateRight(p);
    }
    if (b < -1) {
        if (x<p->r->x) p->r=rotateRight(p->r);
        return rotateLeft(p);
    }
    return p;
}
void clearTree(Node* p) {
    if (!p) return;
    clearTree(p->l);
    clearTree(p->r);
    delete p;
}
int main() {
    int cases[][3]={{30,20,10},{10,20,30},{30,10,20},{10,30,20}};
    for (auto& seq:cases) {
        Node* root=nullptr;
        for (int x:seq) root=add(root,x);
        cout << root->l->x << " " << root->x << " " << root->r->x << endl;
        clearTree(root);
    }
}
