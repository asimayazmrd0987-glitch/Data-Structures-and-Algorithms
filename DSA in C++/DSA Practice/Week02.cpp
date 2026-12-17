#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

void doubleValue(int& value) {
    value *= 2;
}
int main() {
    int a[] = {4, 7, 9};
    int* p = a;
    p++;
    doubleValue(*p);
    for (int x : a) cout << x << " ";
}
