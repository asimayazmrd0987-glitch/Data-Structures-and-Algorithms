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

string pages[CAP];
int top = -1; // No current page yet.

void visitPage() {
    if (top == CAP - 1) {
        cout << "History full.\n";
        return;
    }
    string page;
    if (!readText("Page: ", page)) return;
    pages[++top] = page;
    cout << "Current page: " << pages[top] << '\n';
}

void goBack() {
    // The first page has no previous page. Keep it on the stack.
    if (top < 1) {
        cout << "No previous page.\n";
        return;
    }
    --top;
    cout << "Back to " << pages[top] << '\n';
}

void displayHistory() {
    if (top == -1) cout << "History empty.\n";
    for (int i = top; i >= 0; --i)
        cout << (i == top ? "Current: " : "Earlier: ") << pages[i] << '\n';
}

int main() {
    while (cin) {
        cout << "\n--- University Management ---\n"
             << "1. Visit page\n"
             << "2. Go back\n"
             << "3. Display history\n"
             << "4. Exit\n";
        int choice = number("Choice: ");
        if (!cin || choice == 4) break;
        switch (choice) {
            case 1: visitPage(); break;
            case 2: goBack(); break;
            case 3: displayHistory(); break;
            case 0: break;
            default: cout << "Invalid menu choice.\n";
        }
    }
    return 0;
}
