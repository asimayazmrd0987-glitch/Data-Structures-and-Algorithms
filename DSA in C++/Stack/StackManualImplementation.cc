#include <iostream>
#include <vector>
using namespace std;

// The vector owns the storage. We manage the stack index ourselves.
class Stack {
    vector<int> data;
    size_t count = 0;
public:
    explicit Stack(size_t capacity) : data(capacity) {}

    bool push(int value) {
        if (count == data.size()) return false;
        data[count++] = value;
        return true;
    }

    bool pop() {
        if (empty()) return false;
        count--;
        return true;
    }

    bool peek(int& value) const {
        if (empty()) return false;
        value = data[count - 1];
        return true;
    }

    bool empty() const { return count == 0; }
};

int main() {
    Stack s(5);
    for (int value : {1, 2, 3, 90, 63, 68}) {
        if (!s.push(value)) cout << "Stack full" << endl;
    }
    int value;
    while (s.pop()) {
        if (s.peek(value)) cout << value << endl;
        else cout << "Stack empty" << endl;
    }
}
