
#include <iostream>
using namespace std;

int main() {

    int hashTable[10];

    // Initialize
    for (int i = 0; i < 10; i++) {
        hashTable[i] = -1;
    }

    // Insert values
    int keys[] = {15, 25};

    for (int i = 0; i < 2; i++) {

        int key = keys[i];

        int index = key % 10;

        // Linear probing
        int probes = 0;
        while (hashTable[index] != -1 && probes < 10) {
            probes++;
            index = (index + 1) % 10;
        }

        if (probes == 10) {
            cout << "Table full" << endl;
            break;
        }
        hashTable[index] = key;
    }

    // Display hash table
    cout << "Hash Table:\n";

    for (int i = 0; i < 10; i++) {
        cout << "Index " << i << " = "
             << hashTable[i] << endl;
    }

    // Take input from user
    int searchKey;

    cout << "\nEnter number to search: ";
    if (!(cin >> searchKey) || searchKey < 0) {
        cout << "Use a nonnegative number." << endl;
        return 1;
    }

    // Calculate index
    int index = searchKey % 10;

    bool found = false;

    // Search using linear probing
    for (int i = 0; i < 10; i++) {

        int currentIndex = (index + i) % 10;

        if (hashTable[currentIndex] == searchKey) {
            cout << "Number found at index "
                 << currentIndex << endl;

            found = true;
            break;
        }

        // Stop if an empty position is found
        if (hashTable[currentIndex] == -1) {
            break;
        }
    }

    if (!found) {
        cout << "Number not found!" << endl;
    }

    return 0;
}
