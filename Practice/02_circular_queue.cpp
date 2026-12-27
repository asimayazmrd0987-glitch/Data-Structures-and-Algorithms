#include <iostream>
using namespace std;

class Queue {
    static constexpr int capacity = 3;
    int data[capacity]{};
    int head = 0, count = 0;
public:
    bool push(int value) {
        if (count == capacity) return false;
        // Wrap back to the beginning when the last slot is used.
        data[(head + count) % capacity] = value;
        count++;
        return true;
    }
    bool pop(int& value) {
        if (count == 0) return false;
        value = data[head];
        head = (head + 1) % capacity;
        count--;
        return true;
    }
};

int main() {
    Queue q;
    for (int x : {10, 20, 30}) q.push(x);
    if (!q.push(40)) cout << "Full\n";
    int value;
    if (q.pop(value)) cout << value << '\n';
    q.push(40); // Reuses the first slot.
    while (q.pop(value)) cout << value << '\n';
    cout << "Empty\n";
}
