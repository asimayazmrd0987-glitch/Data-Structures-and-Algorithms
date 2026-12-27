#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
using namespace std;
struct Node { char op; long long val; Node *left, *right; };
void destroy(Node* r){ if(!r) return; destroy(r->left); destroy(r->right); delete r; }
string show(Node* r){ if(!r->op) return to_string(r->val);
    return string(1,r->op)+"("+show(r->left)+","+show(r->right)+")"; }
void clearStack(vector<Node*>& s){ for(Node* n:s) destroy(n); s.clear(); }
Node* build(const string& postfix, bool trace){
    vector<Node*> st; istringstream in(postfix); string t; int pos=0;
    while(in>>t){
        ++pos;
        if(t=="+"||t=="-"||t=="*"){
            if(st.size()<2){ clearStack(st);
                throw runtime_error("operator '"+t+"' at token "+to_string(pos)+" has fewer than two operands"); }
            Node* r=st.back(); st.pop_back();      // right is popped first
            Node* l=st.back(); st.pop_back();
            st.push_back(new Node{t[0],0,l,r});
            if(trace){ cout<<"STACK|"<<t<<"|"; for(Node* n:st) cout<<show(n)<<" "; cout<<"\n"; }
        } else {
            size_t used=0; long long v=0;
            try{ v=stoll(t,&used); }catch(...){ used=0; }
            if(used!=t.size()){ clearStack(st); throw runtime_error("invalid token '"+t+"'"); }
            st.push_back(new Node{0,v,nullptr,nullptr});
        }
    }
    if(st.size()!=1){ size_t n=st.size(); clearStack(st);
        throw runtime_error("final stack holds "+to_string(n)+" trees, expected 1"); }
    return st[0];
}
long long eval(Node* r){ if(!r->op) return r->val;
    long long a=eval(r->left), b=eval(r->right);
    return r->op=='+'?a+b : r->op=='-'?a-b : a*b; }
string token(Node* r){ return r->op?string(1,r->op):to_string(r->val); }
void pre(Node* r){ if(!r) return; cout<<token(r)<<' '; pre(r->left); pre(r->right); }
void post(Node* r){ if(!r) return; post(r->left); post(r->right); cout<<token(r)<<' '; }
void in(Node* r){ if(!r->op){ cout<<r->val; return; }
    cout<<'('; in(r->left); cout<<' '<<r->op<<' '; in(r->right); cout<<')'; }
int height(Node* r){ return r?1+max(height(r->left),height(r->right)):-1; }
int count(Node* r,bool leaves){ if(!r) return 0; bool leaf=!r->op;
    return (leaves?leaf:1)+count(r->left,leaves)+count(r->right,leaves); }
int main(int argc,char** argv){
    int K=argc>1?stoi(argv[1]):5804;
    long long A=2+K%5, B=1+(K/5)%5, C=2+(K/25)%4, D=1+(K/100)%6, E=1+(K/600)%5, F=2+(K/3000)%4;
    cout<<"K="<<K<<" A="<<A<<" B="<<B<<" C="<<C<<" D="<<D<<" E="<<E<<" F="<<F<<"\n";
    auto s=[](long long x){return to_string(x);};
    string p=s(A)+" "+s(B)+" "+s(C)+" * + "+s(D)+" "+s(E)+" + * "+s(F)+" -";
    cout<<"Postfix: "<<p<<"\n";
    Node* root=build(p,true);
    cout<<"Prefix: "; pre(root); cout<<"\nInfix: "; in(root); cout<<"\nPostorder: "; post(root);
    int n=count(root,false), l=count(root,true);
    cout<<"\nNodes="<<n<<" Leaves="<<l<<" Internal="<<n-l<<" Height="<<height(root)<<"\n";
    cout<<"Value="<<eval(root)<<"\n";
    root->left->left->right->left->val=B+2;   // path to leaf B
    cout<<"Value after B+2="<<eval(root)<<"\n";
    destroy(root);
    cout<<"--- tests ---\n";
    for(string e : {"3 4 +","2 3 4 * +","7","6 1 +  2 *","8 2 *  -","1 2 3 +","","4 x +"}){
        try{ Node* r=build(e,false); cout<<"["<<e<<"] => "<<eval(r)<<"\n"; destroy(r); }
        catch(const exception& ex){ cout<<"["<<e<<"] rejected: "<<ex.what()<<"\n"; }
    }
}
