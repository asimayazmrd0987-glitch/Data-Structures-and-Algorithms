
#include <iostream>
using namespace std;

const int SIZE = 10;

int hashTable[SIZE];

// Initialize hash table
void initialize()
{
    for (int i = 0; i < SIZE; i++)
    {
        hashTable[i] = -1;
    }
}

// Hash function
int hashFunction(int key)
{
    return key % SIZE; // 23 becomes 23 %(mod) 10 is 3.
}

// Insert a value
void insert(int key)
{

    if (key < 0) {
        cout << "Use nonnegative keys (-1 means empty).\n";
        return;
    }
    int index = hashFunction(key);

    // Linear probing
    for (int i = 0; i < SIZE; i++)
    {

        int newIndex = (index + i) % SIZE;

        if (hashTable[newIndex] == key)
        {
            cout << "Value already exists!\n";
            return;
        }

        if (hashTable[newIndex] == -1)
        {
            hashTable[newIndex] = key;
            cout << "Inserted: " << key << endl;
            return;
        }
    }

    cout << "Hash table is full!\n";
}

// Search for a value
void search(int key)
{

    if (key < 0) {
        cout << "Use nonnegative keys (-1 means empty).\n";
        return;
    }
    int index = hashFunction(key);

    for (int i = 0; i < SIZE; i++)
    {

        int newIndex = (index + i) % SIZE;

        if (hashTable[newIndex] == key)
        {
            cout << "Value found at index "
                 << newIndex << endl;
            return;
        }

        if (hashTable[newIndex] == -1)
        {
            break;
        }
    }

    cout << "Value not found!\n";
}

// Display hash table
void display()
{

    cout << "\nHash Table:\n";

    for (int i = 0; i < SIZE; i++)
    {
        cout << i << " --> ";

        if (hashTable[i] == -1)
            cout << "Empty";
        else
            cout << hashTable[i];

        cout << endl;
    }
}

int main()
{

    initialize();

    insert(23);
    insert(43);
    insert(13);
    insert(33);

    display();

    search(43);
    search(99);

    return 0;
}
