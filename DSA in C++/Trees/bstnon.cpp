#include <iostream>
#include <string>
#include <vector>
using namespace std;
struct Node { int key; Node *left=nullptr,*right=nullptr; Node(int k):key(k){} };
bool insertKey(Node*& r,int k){ Node** p=&r;
    while(*p){ if(k==(*p)->key) return false; p = k<(*p)->key ? &(*p)->left : &(*p)->right; }
    *p=new Node(k); return true; }
bool search(Node* r,int k,string* path=nullptr,int* cmp=nullptr){
    while(r){ if(path) *path+=to_string(r->key)+" "; if(cmp) ++*cmp;   // one key comparison per node visited
        if(k==r->key) return true;
        r = k<r->key ? r->left : r->right; }
    return false; }
Node* findMin(Node* r){ while(r&&r->left) r=r->left; return r; }
Node* findMax(Node* r){ while(r&&r->right) r=r->right; return r; }
bool removeKey(Node*& r,int k){            // reference updates parent link or root
    if(!r) return false;
    if(k<r->key) return removeKey(r->left,k);
    if(k>r->key) return removeKey(r->right,k);
    if(r->left&&r->right){ int s=findMin(r->right)->key; r->key=s; return removeKey(r->right,s); }
    Node* old=r; r = r->left ? r->left : r->right; delete old; return true; }
void rangeSearch(Node* r,int lo,int hi,vector<int>& out){
    if(!r) return;
    if(r->key>lo) rangeSearch(r->left,lo,hi,out);
    if(r->key>=lo&&r->key<=hi) out.push_back(r->key);
    if(r->key<hi) rangeSearch(r->right,lo,hi,out); }
int height(Node* r){ return r?1+max(height(r->left),height(r->right)):-1; }
string show(Node* r){ if(!r) return "."; if(!r->left&&!r->right) return to_string(r->key);
    return to_string(r->key)+"("+show(r->left)+","+show(r->right)+")"; }
void destroy(Node*& r){ if(!r) return; destroy(r->left); destroy(r->right); delete r; r=nullptr; }
int main(int argc,char** argv){
    int K=argc>1?stoi(argv[1]):5804;
    int key[12]; for(int i=0;i<12;i++){ key[i]=1000+30*i+(37*K+11*i)%29; cout<<"KEY|"<<i<<"|"<<key[i]<<"\n"; }
    Node* t=nullptr;
    for(int j=0;j<12;j++){ int p=(5*j+K%12)%12; insertKey(t,key[p]);
        cout<<"INS|"<<j<<"|"<<p<<"|"<<key[p]<<"|"<<show(t)<<"\n"; }
    cout<<"HEIGHT|"<<height(t)<<"\nMINMAX|"<<findMin(t)->key<<"|"<<findMax(t)->key<<"\n";
    for(int q : {key[(K+3)%12], 2000+K%97}){ string path; int c=0; bool f=search(t,q,&path,&c);
        cout<<"SEARCH|"<<q<<"|"<<path<<"|"<<c<<"|"<<(f?"Found":"Not found")<<"\n"; }
    vector<int> out; rangeSearch(t,key[3],key[8],out);
    cout<<"RANGE|"<<key[3]<<"|"<<key[8]<<"|"; for(int x:out) cout<<x<<" "; cout<<"\n";
    Node* f=nullptr; for(int x:{50,30,70,20,40,60,80,65,75}) insertKey(f,x);
    cout<<"FIXED|start|"<<show(f)<<"\n";
    for(int x:{20,60,70,50}){ removeKey(f,x); cout<<"FIXED|"<<x<<"|"<<show(f)<<"\n"; }
    Node* a=nullptr; int s[12]; for(int i=0;i<12;i++) s[i]=key[i];   // keys already ascend with i
    for(int i=0;i<12;i++) insertKey(a,s[i]);
    cout<<"ASC|"<<height(a)<<"|"<<show(a)<<"\n";
    cout<<"--- tests ---\n";
    string before=show(t);
    cout<<"T1 duplicate insert rejected: "<<(!insertKey(t,key[0])&&before==show(t)?"PASS":"FAIL")<<"\n";
    cout<<"T2 absent delete leaves tree unchanged: "<<(!removeKey(t,9999)&&before==show(t)?"PASS":"FAIL")<<"\n";
    Node* e=nullptr; vector<int> none; rangeSearch(e,1,2,none);
    cout<<"T3 empty tree operations: "<<(!search(e,1)&&!findMin(e)&&!findMax(e)&&!removeKey(e,1)&&none.empty()?"PASS":"FAIL")<<"\n";
    int rootKey=t->key; removeKey(t,rootKey);
    cout<<"T4 delete root "<<rootKey<<": "<<(!search(t,rootKey)?"PASS":"FAIL")<<", new root "<<t->key<<"\n";
    insertKey(e,5); removeKey(e,5);
    cout<<"T5 delete only node resets root: "<<(e==nullptr?"PASS":"FAIL")<<"\n";
    destroy(t); destroy(f); destroy(a);
}
