#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

void increment(int* p) {
    if (p != nullptr) (*p)++;
}
int main() {
    int x = 7;
    int* p = &x;
    *p = 10;
    cout << x << " ";
    increment(p);
    increment(nullptr);
    cout << x;
}
