
#include <iostream>
using namespace std;

const int capacity = 5;

int stack[capacity];
int top = -1;

bool push(int x)
{
    if (top == capacity - 1)
    {
        cout << "Stack Overflow!" << endl;
        return false;
    }

    top++;
    stack[top] = x;

    return true;
}

bool pop()
{
    if (top == -1)
    {
        cout << "Stack Underflow!" << endl;
        return false;
    }

    cout << "Removed: " << stack[top] << endl;
    top--;

    return true;
}

bool peek()
{
    if (top == -1)
    {
        cout << "Stack is empty!" << endl;
        return false;
    }

    cout << "Top element: " << stack[top] << endl;
    return true;
}

bool isEmpty()
{
    return top == -1;
}

bool isFull()
{
    return top == capacity - 1;
}

void display()
{
    if (isEmpty())
    {
        cout << "Stack is empty!" << endl;
        return;
    }

    cout << "Stack elements (TOP to BOTTOM): ";

    for (int i = top; i >= 0; i--)
    {
        cout << stack[i] << " ";
    }

    cout << endl;
}

int main()
{
    push(10);
    push(20);
    push(30);

    display();

    peek();

    pop();

    display();

    push(40);
    push(50);

    display();

    return 0;
}
