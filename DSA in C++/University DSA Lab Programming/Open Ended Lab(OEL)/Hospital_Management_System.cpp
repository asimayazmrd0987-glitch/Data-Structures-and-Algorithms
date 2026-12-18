#include <iostream>
#include <string>
using namespace std;

string patients[50];
int front = 0;
int rear = -1;

void enqueue() {
    if (rear == 49) {
        cout << "Queue is full!" << endl;
        return;
    }

    rear++;

    cout << "Enter patient name: ";
    getline(cin >> ws, patients[rear]);

    cout << "Patient added successfully!" << endl;
}

void dequeue() {
    if (front > rear) {
        cout << "No patients waiting!" << endl;
        return;
    }

    cout << "Calling patient: " << patients[front] << endl;

    front++;

    if (front > rear) {
        front = 0;
        rear = -1;
    }
}

void display() {
    if (front > rear) {
        cout << "Queue is empty!" << endl;
        return;
    }

    cout << "Waiting patients:" << endl;

    for (int i = front; i <= rear; i++) {
        cout << patients[i] << endl;
    }
}

int main() {
    int choice;

    do {
        cout << "\n--- Hospital Management ---\n";
        cout << "1. Add Patient\n";
        cout << "2. Call Next Patient\n";
        cout << "3. Display Patients\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";
        if (!(cin >> choice))
            return 0;

        switch (choice) {
            case 1:
                enqueue();
                break;

            case 2:
                dequeue();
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