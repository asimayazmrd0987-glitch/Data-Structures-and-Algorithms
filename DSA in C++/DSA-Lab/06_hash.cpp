#include <iostream>
using namespace std;
const int N = 10;
int table[N];
bool used[N] = {};
// With no deletion, the first empty slot ends a search.
int locate(int key)
{
    int home = (key % N + N) % N;
    for (int i = 0; i < N; i++)
    {
        int pos = (home + i) % N;
        if (!used[pos] || table[pos] == key)
            return pos;
    }
    return -1;
}
void insert(int key)
{
    int pos = locate(key);
    if (pos == -1)
    {
        cout << "Full\n";
        return;
    }
    used[pos] = true;
    table[pos] = key;
}
int search(int key)
{
    int pos = locate(key);
    if (pos == -1 || !used[pos])
        return -1;
    return pos;
}
int main()
{
    for (int x : {12, 25, 34, 15, 35})
        insert(x);
    for (int i = 0; i < N; i++)
    {
        cout << i << " ";
        if (used[i])
            cout << table[i];
        else
            cout << "empty";
        cout << "\n";
    }
    cout << "Index of 35 = " << search(35); // 7
}
