#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

bool insertAt(int a[], int& n, int cap, int k, int x) {
    if (n == cap || k < 0 || k > n) return false;
    for (int i = n; i > k; i--) a[i] = a[i-1];
    a[k] = x;
    ++n;
    return true;
}
bool eraseAt(int a[], int& n, int k) {
    if (k < 0 || k >= n) return false;
    for (int i = k; i < n-1; i++) a[i] = a[i+1];
    --n;
    return true;
}
int main() {
    int a[5] = {10,20,30}, n = 3;
    insertAt(a,n,5,1,15);
    for (int i=0; i<n; i++) cout << a[i] << " ";
    cout << endl;
    eraseAt(a,n,2);
    for (int i=0; i<n; i++) cout << a[i] << " ";
}
