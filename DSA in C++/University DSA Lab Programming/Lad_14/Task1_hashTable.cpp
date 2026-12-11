
#include <iostream>
using namespace std;

int main() {

    int hashTable[10];

    // Initialize all positions with -1
    for (int i = 0; i < 10; i++) {
        hashTable[i] = -1;
    }

    // Display the hash table
    for (int i = 0; i < 10; i++) {
        cout << "Index " << i << " = "
             << hashTable[i] << endl;
    }

    return 0;
}
