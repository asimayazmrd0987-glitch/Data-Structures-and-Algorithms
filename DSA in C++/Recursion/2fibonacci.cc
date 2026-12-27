#include <iostream>
using namespace std;

int fibonacci(int n)
{
    if (n == 0)
        return 0;

    if (n == 1)
        return 1;

    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main()
{

    int n;
    cout << "Enter value for n :";
    // Limit input to prevent overflow or excessive recursion.
    if (!(cin >> n) || n < 0 || n > 35) {
        cout << "Enter an integer from 0 to 35." << endl;
        return 1;
    }

    cout << fibonacci(n) << endl;
    cout << "End Successfully!" << endl;
}
