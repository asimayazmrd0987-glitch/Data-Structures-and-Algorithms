#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

struct GeneralNode { int x; vector<GeneralNode*> children; };
struct Node { int x; Node *left, *right; };
Node* insert(Node* p,int x) {
    if (!p) return new Node{x,nullptr,nullptr};
    if (x<p->x) p->left=insert(p->left,x);
    if (x>p->x) p->right=insert(p->right,x);
    return p;
}
bool contains(Node* p,int x) {
    while (p && p->x!=x)
        p = x<p->x ? p->left : p->right;
    return p!=nullptr;
}
void visit(Node* p,int order) {
    if (!p) return;
    if (order==1) cout << p->x << " ";
    visit(p->left,order);
    if (order==2) cout << p->x << " ";
    visit(p->right,order);
    if (order==3) cout << p->x << " ";
}
Node* erase(Node* p,int x) {
    if (!p) return nullptr;
    if (x<p->x) p->left=erase(p->left,x);
    else if (x>p->x) p->right=erase(p->right,x);
    else {
        if (!p->left || !p->right) {
            Node* child=p->left ? p->left : p->right;
            delete p;
            return child;
        }
        Node* s=p->right;
        while (s->left) s=s->left;
        p->x=s->x;
        p->right=erase(p->right,s->x);
    }
    return p;
}
void clearTree(Node* p) {
    if (!p) return;
    clearTree(p->left);
    clearTree(p->right);
    delete p;
}
int main() {
    Node* root=nullptr;
    for (int x:{50,30,70,20,40,60,80}) root=insert(root,x);
    for (int k=1;k<=3;k++) { visit(root,k); cout << endl; }
    root=erase(root,50);
    visit(root,2);
    cout << endl << "Contains 50? " << contains(root,50);
    clearTree(root);
}
