#include <iostream>
#include <algorithm>
using namespace std;
struct Node
{
    int key;
    Node *left, *right;
    int height;
};
int h(Node *p) { return p ? p->height : 0; }
void update(Node *p) { p->height = 1 + max(h(p->left), h(p->right)); }
Node *rotateRight(Node *p)
{
    Node *child = p->left;
    p->left = child->right;
    child->right = p;
    update(p);
    update(child);
    return child;
}
Node *rotateLeft(Node *p)
{
    Node *child = p->right;
    p->right = child->left;
    child->left = p;
    update(p);
    update(child);
    return child;
}
Node *insert(Node *p, int x, bool avl)
{
    if (!p)
        return new Node{x, nullptr, nullptr, 1};
    if (x < p->key)
        p->left = insert(p->left, x, avl);
    else if (x > p->key)
        p->right = insert(p->right, x, avl);
    else
        return p; // ignore duplicates
    update(p);
    if (!avl)
        return p; // ordinary BST stops here
    int balance = h(p->left) - h(p->right);
    if (balance > 1)
    {
        if (x > p->left->key)
            p->left = rotateLeft(p->left); // LR
        return rotateRight(p);
    }
    if (balance < -1)
    {
        if (x < p->right->key)
            p->right = rotateRight(p->right); // RL
        return rotateLeft(p);
    }
    return p;
}
bool search(Node *p, int x)
{
    while (p)
    {
        if (x == p->key)
            return true;
        if (x < p->key)
            p = p->left;
        else
            p = p->right;
    }
    return false;
}
void inorder(Node *p)
{
    if (!p)
        return;
    inorder(p->left);
    cout << p->key << " "; // move before both calls for preorder, after for postorder
    inorder(p->right);
}
void clearTree(Node *p)
{
    if (!p)
        return;
    clearTree(p->left);
    clearTree(p->right);
    delete p;
}
int main()
{
    for (bool avl : {false, true})
    {
        Node *root = nullptr;
        for (int x : {30, 10, 20})
            root = insert(root, x, avl);
        cout << (avl ? "AVL" : "BST") << " root " << root->key << " inorder ";
        inorder(root);
        cout << " found 20? " << boolalpha << search(root, 20) << "\n";
        clearTree(root);
    }
}
