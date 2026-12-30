#include <iostream>
using namespace std;
const int capacity = 8;
bool insertAt(int a[], int &n, int pos, int x)
{
    if (n == capacity || pos < 0 || pos > n)
        return false;
    for (int i = n; i > pos; i--)
        a[i] = a[i - 1];
    a[pos] = x;
    n++;
    return true;
}
bool eraseAt(int a[], int &n, int pos)
{
    if (pos < 0 || pos >= n)
        return false;
    for (int i = pos; i < n - 1; i++)
        a[i] = a[i + 1];
    n--;
    return true;
}
int main()
{
    int a[capacity] = {10, 30, 40}, n = 3;
    insertAt(a, n, 1, 20);
    eraseAt(a, n, 2);
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";
    // Expected 10 20 40. Try inserting at index n.
}
