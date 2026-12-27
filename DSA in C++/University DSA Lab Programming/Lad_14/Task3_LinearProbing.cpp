
#include <iostream>
using namespace std;

int main() {

    int hashTable[10];

    // Initialize hash table
    for (int i = 0; i < 10; i++) {
        hashTable[i] = -1;
    }

    // Insert 15 and 25
    int keys[] = {15, 25};

    for (int i = 0; i < 2; i++) {

        int key = keys[i];

        // Calculate original index
        int index = key % 10;

        // Linear probing
        int probes = 0;
        while (hashTable[index] != -1 && probes < 10) {
            probes++;
            index = (index + 1) % 10;
        }

        // Insert value
        if (probes == 10) {
            cout << "Table full" << endl;
            break;
        }
        hashTable[index] = key;
    }

    // Display table
    for (int i = 0; i < 10; i++) {
        cout << "Index " << i << " = "
             << hashTable[i] << endl;
    }

    return 0;
}
