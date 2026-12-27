#include <iostream>
using namespace std;

int main() {
    int arr[5] = {1, 2, 3, 4, 5};
    int index;

    cout << "Enter an index: ";
    if (!(cin >> index) || index < 0 || index >= 5) {
        cout << "Invalid index (choose 0 to 4)\n";
        return 1;
    }
    cout << arr[index] << endl;
}
