#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

void bubble(int a[], int n) {
    for (int i=0; i<n-1; ++i) {
        bool changed = false;
        for (int j=0; j<n-i-1; ++j)
            if (a[j]>a[j+1]) {
                swap(a[j],a[j+1]);
                changed = true;
            }
        if (!changed) break;
    }
}
void insertion(int a[], int n) {
    for (int i=1; i<n; ++i) {
        int key=a[i], j=i-1;
        while (j>=0 && a[j]>key) {
            a[j+1]=a[j];
            --j;
        }
        a[j+1]=key;
    }
}
void selection(int a[], int n) {
    for (int i=0; i<n-1; ++i) {
        int smallest=i;
        for (int j=i+1; j<n; ++j)
            if (a[j]<a[smallest]) smallest=j;
        swap(a[i],a[smallest]);
    }
}
int main() {
    for (auto sortFn : {bubble,insertion,selection}) {
        int a[]={5,3,4,1};
        sortFn(a,4);
        for (int x:a) cout << x << " ";
        cout << endl;
    }
}
