#include <iostream>
#include <string>
#include <vector>
#include <climits>
using namespace std;
struct Node { int key,h=0; Node *left=nullptr,*right=nullptr; Node(int k):key(k){} };
Node* root=nullptr; bool trace=false;
int H(Node* n){ return n?n->h:-1; }
int BF(Node* n){ return H(n->left)-H(n->right); }
void update(Node* n){ n->h=1+max(H(n->left),H(n->right)); }
string show(Node* r){ if(!r) return "."; if(!r->left&&!r->right) return to_string(r->key);
    return to_string(r->key)+"("+show(r->left)+","+show(r->right)+")"; }
Node* rotateRight(Node* z){ Node* y=z->left; z->left=y->right; y->right=z;
#ifndef BUG
    update(z);
#endif
    update(y); return y; }
Node* rotateLeft(Node* z){ Node* y=z->right; z->right=y->left; y->left=z;
#ifndef BUG
    update(z);
#endif
    update(y); return y; }
Node* rebalance(Node* z){
    update(z); int b=BF(z);
    if(b>=-1&&b<=1) return z;
    int c=BF(b>1?z->left:z->right);
    string type = b>1 ? (c>=0?"LL":"LR") : (c<=0?"RR":"RL");
    int zk=z->key; string before=show(z), whole=show(root);
    if(type=="LR") z->left=rotateLeft(z->left);
    if(type=="RL") z->right=rotateRight(z->right);
    Node* top = (b>1) ? rotateRight(z) : rotateLeft(z);
    if(trace) cout<<"ROT|"<<zk<<"|"<<b<<"|"<<c<<"|"<<type<<"|"<<before<<"|"<<show(top)<<"|"<<whole<<"\n";
    return top; }
Node* insertKey(Node* n,int k){
    if(!n){ Node* m=new Node(k); if(!root) root=m; return m; }
    if(k<n->key) n->left=insertKey(n->left,k);
    else if(k>n->key) n->right=insertKey(n->right,k);
    else return n;
    return rebalance(n); }
Node* removeKey(Node* n,int k){
    if(!n) return nullptr;
    if(k<n->key) n->left=removeKey(n->left,k);
    else if(k>n->key) n->right=removeKey(n->right,k);
    else if(n->left&&n->right){ Node* s=n->right; while(s->left) s=s->left;
        n->key=s->key; n->right=removeKey(n->right,s->key); }
    else { Node* c=n->left?n->left:n->right; delete n; return c; }
    return rebalance(n); }
bool search(Node* n,int k){ while(n&&n->key!=k) n=k<n->key?n->left:n->right; return n; }
// returns the recomputed height, clears ok on any violation
int check(Node* n,long lo,long hi,bool& ok){
    if(!n) return -1;
    if(n->key<=lo||n->key>=hi) ok=false;
    int l=check(n->left,lo,n->key,ok), r=check(n->right,n->key,hi,ok);
    int h=1+max(l,r); if(l-r>1||r-l>1||n->h!=h) ok=false;
    return h; }
bool valid(Node* n){ bool ok=true; check(n,LONG_MIN,LONG_MAX,ok); return ok; }
void destroy(Node* r){ if(!r) return; destroy(r->left); destroy(r->right); delete r; }
void reset(){ destroy(root); root=nullptr; }
void add(int k){ root=insertKey(root,k); }
int main(int argc,char** argv){
    int K=argc>1?stoi(argv[1]):5804;
    int key[12]; for(int i=0;i<12;i++) key[i]=1000+30*i+(37*K+11*i)%29;
    trace=true;
    for(int j=0;j<12;j++){ int k=key[(5*j+K%12)%12]; cout<<"BEGIN|"<<k<<"\n"; add(k); cout<<"AFTER|"<<k<<"|"<<show(root)<<"\n"; }
    for(int k:{key[(K+2)%12], key[(K+7)%12]}){ cout<<"DEL|"<<k<<"\n"; root=removeKey(root,k);
        cout<<"DELAFTER|"<<k<<"|"<<show(root)<<"|"<<(valid(root)?"valid":"INVALID")<<"\n"; }
    reset();
    int demo[4][3]={{30,20,10},{10,20,30},{30,10,20},{10,30,20}};
    const char* name[4]={"LL","RR","LR","RL"};
    for(int i=0;i<4;i++){ cout<<"DEMO|"<<name[i]<<"\n"; for(int x:demo[i]) add(x); reset(); }
    for(int x:{2,1,4,3,5}) add(x);
    cout<<"TIE|before|"<<show(root)<<"\n"; root=removeKey(root,1); cout<<"TIE|after|"<<show(root)<<"\n";
    trace=false; reset();
    cout<<"--- tests ---\n";
    for(int i=1;i<=100;i++) add(i);
    cout<<"T1 100 ascending inserts: "<<(valid(root)&&root->h<=8?"PASS":"FAIL")<<" (height "<<H(root)<<")\n";
    add(50); cout<<"T2 duplicate insert keeps tree valid: "<<(valid(root)?"PASS":"FAIL")<<"\n";
    root=removeKey(root,500); cout<<"T3 absent delete: "<<(valid(root)&&!search(root,500)?"PASS":"FAIL")<<"\n";
    for(int i=1;i<=100;i+=2) root=removeKey(root,i);
    cout<<"T4 delete 50 odd keys: "<<(valid(root)&&!search(root,51)&&search(root,52)?"PASS":"FAIL")<<"\n";
    for(int i=2;i<=100;i+=2) root=removeKey(root,i);
    cout<<"T5 delete all keys: "<<(!root?"PASS":"FAIL")<<"\n";
}
