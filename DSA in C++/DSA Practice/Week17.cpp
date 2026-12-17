#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

int main() {
    int* p=new int(42);
    cout << *p << " ";
    delete p;
    p=nullptr;
    int* a=new int[3]{10,20,30};
    cout << a[1] << " ";
    delete[] a;
    a=nullptr;
    vector<int> values={10,20,30};
    cout << values[1];
}
