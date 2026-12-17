#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

void radix(vector<int>& a) {
    if (a.empty()) return;
    int high=*max_element(a.begin(),a.end());
    for (long long place=1; place<=high; place*=10) {
        vector<int> buckets[10];
        for (int x:a) buckets[(x/place)%10].push_back(x);
        int i=0;
        for (auto& bucket:buckets)
            for (int x:bucket) a[i++]=x;
    }
}
void sink(vector<int>& a, int n, int i) {
    while (2*i+1<n) {
        int child=2*i+1;
        if (child+1<n && a[child+1]>a[child]) ++child;
        if (a[i]>=a[child]) break;
        swap(a[i],a[child]);
        i=child;
    }
}
void heapSort(vector<int>& a) {
    int n=a.size();
    for (int i=n/2-1; i>=0; --i) sink(a,n,i);
    for (int end=n-1; end>0; --end) {
        swap(a[0],a[end]);
        sink(a,end,0);
    }
}
int main() {
    for (auto fn : {radix,heapSort}) {
        vector<int> a={21,13,12,11};
        fn(a);
        for (int x:a) cout << x << " ";
        cout << endl;
    }
}
