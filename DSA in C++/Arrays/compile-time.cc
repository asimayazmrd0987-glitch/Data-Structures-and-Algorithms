#include <iostream>
using namespace std;

int divide(int a, int b)
{
    return a / b;
}

int main()
{
    int x = 10, y = 0;
    if (y == 0) cout << "Cannot divide by zero" << endl;
    else cout << divide(x, y);
    return 0;
}