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

int main() {
    while (cin) {
        cout << "\n--- University Management ---\n"
             << "1. Add student\n"
             << "2. Delete student\n"
             << "3. Search student\n"
             << "4. Display students\n"
             << "5. Exit\n";
        int choice = number("Choice: ");
        if (!cin || choice == 5) break;
        switch (choice) {
            case 1: addStudent(); break;
            case 2: deleteStudent(); break;
            case 3: searchStudent(); break;
            case 4: displayStudents(); break;
            case 0: break;
            default: cout << "Invalid menu choice.\n";
        }
    }
    clearStudents();
    return 0;
}
