#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

void reverseQueue(queue<int>& q) {
    if (q.empty()) return;
    int x = q.front();
    q.pop();
    reverseQueue(q);
    q.push(x);
}
void show(stack<int>& s) {
    if (s.empty()) return;
    int x = s.top();
    s.pop();
    show(s);
    cout << x << " ";
    s.push(x);
}
int main() {
    stack<int> s;
    queue<int> q;
    for (int v : {1,2,3}) { s.push(v); q.push(v); }
    show(s);
    cout << endl;
    reverseQueue(q);
    while (!q.empty()) { cout << q.front() << " "; q.pop(); }
}
