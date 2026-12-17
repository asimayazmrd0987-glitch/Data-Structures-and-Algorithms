#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

int main() {
    int n = 4, pairs = 0, steps = 0;
    for (int i = 0; i < n; i++)
        for (int j = i+1; j < n; j++)
            pairs++;
    for (int i = 1; i <= n; i *= 2) steps++;
    cout << pairs << " pairs, " << steps << " doubling steps";
}
