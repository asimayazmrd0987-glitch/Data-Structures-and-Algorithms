#include <iostream>
#include <string>
using namespace std;

string history[50];
int top = -1;

void push() {
    if (top == 49) {
        cout << "Stack is full!" << endl;
        return;
    }

    top++;

    cout << "Enter webpage: ";
    cin >> history[top];

    cout << "Webpage visited!" << endl;
}

void pop() {
    if (top <= 0) {
        cout << "No previous webpage!" << endl;
        return;
    }

    top--;

    cout << "Current webpage: " << history[top] << endl;
}

void display() {
    if (top == -1) {
        cout << "History is empty!" << endl;
        return;
    }

    cout << "Browsing history:" << endl;

    for (int i = top; i >= 0; i--) {
        cout << history[i] << endl;
    }
}

int main() {
    int choice;

    do {
        cout << "\n--- Browser History ---\n";
        cout << "1. Visit Webpage\n";
        cout << "2. Go Back\n";
        cout << "3. Display History\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";
        if (!(cin >> choice))
            return 0;

        switch (choice) {
            case 1:
                push();
                break;

            case 2:
                pop();
                break;

            case 3:
                display();
                break;

            case 4:
                cout << "Exiting..." << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
        }

    } while (choice != 4);

    return 0;
}