#include <iostream>
using namespace std;
const int N = 3;
struct Stack
{
    int a[N], top = -1;
    void push(int x)
    {
        if (top == N - 1)
        {
            cout << "Full\n";
            return;
        }
        top++;
        a[top] = x;
    }
    void pop()
    {
        if (top == -1)
        {
            cout << "Empty\n";
            return;
        }
        cout << a[top] << " ";
        top--;
    }
};
struct CircularQueue
{
    int a[N], front = 0, rear = 0, count = 0;
    // rear is the next free position when there is room.
    void enqueue(int x)
    {
        if (count == N)
        {
            cout << "Full\n";
            return;
        }
        a[rear] = x;
        rear = (rear + 1) % N;
        count++;
    }
    void dequeue()
    {
        if (count == 0)
        {
            cout << "Empty\n";
            return;
        }
        cout << a[front] << " ";
        front = (front + 1) % N;
        count--;
    }
};
int main()
{
    Stack s;
    CircularQueue q;
    for (int x : {10, 20, 30})
    {
        s.push(x);
        q.enqueue(x);
    }
    s.pop();
    q.dequeue();   // 30 10
    q.enqueue(40); // reuse index 0
    q.dequeue();
    q.dequeue();
    q.dequeue();
    q.dequeue(); // 20 30 40 Empty
}
