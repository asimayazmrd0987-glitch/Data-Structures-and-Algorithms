#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

void mergeSort(int a[], int l, int r) {
    if (l>=r) return;
    int m=l+(r-l)/2;
    mergeSort(a,l,m);
    mergeSort(a,m+1,r);
    vector<int> temp;
    int i=l, j=m+1;
    while (i<=m && j<=r) {
        if (a[i]<=a[j]) temp.push_back(a[i++]);
        else temp.push_back(a[j++]);
    }
    while (i<=m) temp.push_back(a[i++]);
    while (j<=r) temp.push_back(a[j++]);
    for (int k=l; k<=r; ++k) a[k]=temp[k-l];
}
void quickSort(int a[], int l, int r) {
    if (l>=r) return;
    int pivot=a[r], i=l;
    for (int j=l; j<r; ++j)
        if (a[j]<pivot) {
            swap(a[i],a[j]);
            ++i;
        }
    swap(a[i],a[r]);
    quickSort(a,l,i-1);
    quickSort(a,i+1,r);
}
int main() {
    for (auto fn : {mergeSort,quickSort}) {
        int a[]={5,3,4,1};
        fn(a,0,3);
        for (int x:a) cout << x << " ";
        cout << endl;
    }
}
