#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <utility>
using namespace std;

struct Stack {
    int a[3], top = -1;
    bool push(int x) {
        if (top == 2) return false;
        a[++top] = x;
        return true;
    }
    bool pop(int& x) {
        if (top == -1) return false;
        x = a[top--];
        return true;
    }
};
struct Queue {
    int a[3], front = 0, count = 0;
    bool enqueue(int x) {
        if (count == 3) return false;
        a[(front+count)%3] = x;
        ++count;
        return true;
    }
    bool dequeue(int& x) {
        if (!count) return false;
        x = a[front];
        front = (front+1)%3;
        --count;
        return true;
    }
};
int main() {
    Stack s;
    Queue q;
    int x;
    for (int v : {10,20}) { s.push(v); q.enqueue(v); }
    if (s.pop(x)) cout << "Stack " << x << endl;
    if (q.dequeue(x)) cout << "Queue " << x << endl;
    q.enqueue(30);
    q.enqueue(40);
    while (q.dequeue(x)) cout << x << " ";
}
