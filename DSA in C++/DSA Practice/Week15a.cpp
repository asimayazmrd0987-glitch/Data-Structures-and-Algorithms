#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

int linear(int a[],int n,int key) {
    for (int i=0;i<n;i++) if (a[i]==key) return i;
    return -1;
}
int binary(int a[],int n,int key) {
    int l=0,r=n-1;
    while (l<=r) {
        int m=l+(r-l)/2;
        if (a[m]==key) return m;
        if (a[m]<key) l=m+1;
        else r=m-1;
    }
    return -1;
}
int main() {
    int a[]={2,5,8,12,19};
    for (int key:{12,9})
        cout << linear(a,5,key) << " " << binary(a,5,key) << endl;
}
