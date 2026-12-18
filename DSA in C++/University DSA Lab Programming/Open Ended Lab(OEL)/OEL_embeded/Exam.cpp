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

string patients[CAP];
int frontIndex = 0, waiting = 0;

void addPatient() {
    if (waiting == CAP) {
        cout << "Queue full.\n";
        return;
    }
    string name;
    if (!readText("Patient name: ", name)) return;
    // Wrap around to reuse slots freed by earlier calls.
    int rear = (frontIndex + waiting) % CAP;
    patients[rear] = name;
    ++waiting;
    cout << "Queued " << name << '\n';
}

void callPatient() {
    if (!waiting) {
        cout << "No patients waiting.\n";
        return;
    }
    cout << "Calling " << patients[frontIndex] << '\n';
    frontIndex = (frontIndex + 1) % CAP;
    --waiting;
}

void displayPatients() {
    if (!waiting) cout << "No patients waiting.\n";
    for (int i = 0; i < waiting; ++i)
        cout << i + 1 << ". " << patients[(frontIndex + i) % CAP] << '\n';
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
             << "1. Add patient\n"
             << "2. Call patient\n"
             << "3. Display patients\n"
             << "4. Visit page\n"
             << "5. Go back\n"
             << "6. Display history\n"
             << "7. Exit\n";
        int choice = number("Choice: ");
        if (!cin || choice == 7) break;
        switch (choice) {
            case 1: addPatient(); break;
            case 2: callPatient(); break;
            case 3: displayPatients(); break;
            case 4: visitPage(); break;
            case 5: goBack(); break;
            case 6: displayHistory(); break;
            case 0: break;
            default: cout << "Invalid menu choice.\n";
        }
    }
    return 0;
}
