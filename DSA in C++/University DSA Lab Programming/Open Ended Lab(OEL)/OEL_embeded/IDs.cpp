#include <iostream>
#include <string>
#include <sstream>
using namespace std;

const int CAP = 50;

// Read a whole line so that names with spaces work.
bool readText(string prompt, string& value) {
    cout << prompt;
    if (!getline(cin, value)) return false;
    if (value.find_first_not_of(" \t\r") == string::npos) {
        cout << "Empty input. Try again.\n";
        return false;
    }
    return true;
}

// Return zero for invalid input. All valid choices and IDs are positive.
int number(string prompt) {
    string line;
    if (!readText(prompt, line)) return 0;
    istringstream input(line);
    int n;
    char extra;
    if (!(input >> n) || n <= 0 || (input >> extra)) {
        cout << "Enter a positive whole number.\n";
        return 0;
    }
    return n;
}

int ids[CAP], used = 0;

int searchID(int key) {
    // Linear search also works before sorting.
    for (int i = 0; i < used; ++i)
        if (ids[i] == key) return i;
    return -1;
}

void storeID() {
    if (used == CAP) {
        cout << "ID array full.\n";
        return;
    }
    int key = number("New ID: ");
    if (!key) return;
    if (searchID(key) != -1) cout << "Duplicate ID.\n";
    else {
        ids[used++] = key;
        cout << "Stored " << key << '\n';
    }
}

void lookupID() {
    int key = number("Find ID: ");
    if (!key) return;
    int i = searchID(key);
    if (i == -1) cout << "ID not found.\n";
    else cout << "Found at index " << i << '\n';
}

void displayIDs() {
    if (!used) cout << "No IDs.\n";
    else {
        cout << "IDs:";
        for (int i = 0; i < used; ++i) cout << " " << ids[i];
        cout << '\n';
    }
}

void sortIDs() {
    // Each pass moves the largest remaining ID to the right.
    for (int i = 0; i < used - 1; ++i) {
        bool changed = false;
        for (int j = 0; j < used - i - 1; ++j) {
            if (ids[j] > ids[j + 1]) {
                int temp = ids[j];
                ids[j] = ids[j + 1];
                ids[j + 1] = temp;
                changed = true;
            }
        }
        if (!changed) break;
    }
    displayIDs();
}

int main() {
    while (cin) {
        cout << "\n--- University Management ---\n"
             << "1. Store ID\n"
             << "2. Lookup ID\n"
             << "3. Sort IDs\n"
             << "4. Display IDs\n"
             << "5. Exit\n";
        int choice = number("Choice: ");
        if (!cin || choice == 5) break;
        switch (choice) {
            case 1: storeID(); break;
            case 2: lookupID(); break;
            case 3: sortIDs(); break;
            case 4: displayIDs(); break;
            case 0: break;
            default: cout << "Invalid menu choice.\n";
        }
    }
    return 0;
}
