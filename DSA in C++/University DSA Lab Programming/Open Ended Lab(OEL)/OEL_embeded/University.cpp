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

struct Student {
    int id;
    string name;
    Student* next;
};
Student* head = nullptr;

Student* findStudent(int id) {
    for (Student* p = head; p; p = p->next)
        if (p->id == id) return p;
    return nullptr;
}

void addStudent() {
    int id = number("Student ID: ");
    if (!id) return;
    if (findStudent(id)) {
        cout << "Duplicate student ID.\n";
        return;
    }
    string name;
    if (!readText("Name: ", name)) return;
    head = new Student{id, name, head}; // Link to the old head first.
    cout << "Added " << name << '\n';
}

void deleteStudent() {
    int id = number("Delete ID: ");
    if (!id) return;
    Student* prev = nullptr;
    Student* cur = head;
    while (cur && cur->id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (!cur) {
        cout << "Student not found.\n";
        return;
    }
    if (prev) prev->next = cur->next;
    else head = cur->next;
    delete cur;
    cout << "Deleted " << id << '\n';
}

void searchStudent() {
    int id = number("Search ID: ");
    if (!id) return;
    Student* p = findStudent(id);
    if (p) cout << "Found " << p->id << " " << p->name << '\n';
    else cout << "Student not found.\n";
}

void displayStudents() {
    if (!head) cout << "No students.\n";
    for (Student* p = head; p; p = p->next)
        cout << p->id << " " << p->name << '\n';
}

void clearStudents() {
    while (head) {
        Student* old = head;
        head = head->next;
        delete old;
    }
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
             << "1. Add student\n"
             << "2. Delete student\n"
             << "3. Search student\n"
             << "4. Display students\n"
             << "5. Add patient\n"
             << "6. Call patient\n"
             << "7. Display patients\n"
             << "8. Visit page\n"
             << "9. Go back\n"
             << "10. Display history\n"
             << "11. Store ID\n"
             << "12. Lookup ID\n"
             << "13. Sort IDs\n"
             << "14. Display IDs\n"
             << "15. Exit\n";
        int choice = number("Choice: ");
        if (!cin || choice == 15) break;
        switch (choice) {
            case 1: addStudent(); break;
            case 2: deleteStudent(); break;
            case 3: searchStudent(); break;
            case 4: displayStudents(); break;
            case 5: addPatient(); break;
            case 6: callPatient(); break;
            case 7: displayPatients(); break;
            case 8: visitPage(); break;
            case 9: goBack(); break;
            case 10: displayHistory(); break;
            case 11: storeID(); break;
            case 12: lookupID(); break;
            case 13: sortIDs(); break;
            case 14: displayIDs(); break;
            case 0: break;
            default: cout << "Invalid menu choice.\n";
        }
    }
    clearStudents();
    return 0;
}
