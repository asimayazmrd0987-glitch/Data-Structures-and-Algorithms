#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

void add(vector<int>& h,int x) {
    h.push_back(x);
    int i=h.size()-1;
    while (i>0) {
        int p=(i-1)/2;
        if (h[p]>=h[i]) break;
        swap(h[p],h[i]);
        i=p;
    }
}
bool removeMax(vector<int>& h,int& x) {
    if (h.empty()) return false;
    x=h[0];
    h[0]=h.back();
    h.pop_back();
    int i=0,n=h.size();
    while (2*i+1<n) {
        int c=2*i+1;
        if (c+1<n && h[c+1]>h[c]) ++c;
        if (h[i]>=h[c]) break;
        swap(h[i],h[c]);
        i=c;
    }
    return true;
}
int main() {
    vector<int> h;
    for (int x:{40,20,30,50}) add(h,x);
    int value;
    while (removeMax(h,value)) cout << value << " ";
}
