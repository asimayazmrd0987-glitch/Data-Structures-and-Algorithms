
#include <iostream>
using namespace std;

int main() {

    int hashTable[10];

    // Initialize
    for (int i = 0; i < 10; i++) {
        hashTable[i] = -1;
    }

    // Insert 12
    int key = 12;
    int index = key % 10;
    hashTable[index] = key;

    // Insert 25
    key = 25;
    index = key % 10;
    hashTable[index] = key;

    // Insert 34
    key = 34;
    index = key % 10;
    hashTable[index] = key;

    // Display
    for (int i = 0; i < 10; i++) {
        cout << "Index " << i << " = "
             << hashTable[i] << endl;
    }

    return 0;
}
