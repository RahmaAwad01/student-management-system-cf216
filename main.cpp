#include <iostream>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

const int SUBJECTS_COUNT = 5;

struct Student {
    string id;  // Student IDs can contain letters and numbers.
    string name;
    double grades[SUBJECTS_COUNT];
    double average;
};

struct Node {
    Student data;
    Node* next;

    Node(const Student& student) {
        data = student;
        next = nullptr;
    }
};

class StudentList {
private:
    Node* head;

    Node* findNode(const string& id) const {
        Node* current = head;

        while (current != nullptr) {
            if (current->data.id == id) {
                return current;
            }
            current = current->next;
        }

        return nullptr;
    }

    void readGrades(Student& student) {
        double total = 0;

        for (int i = 0; i < SUBJECTS_COUNT; i++) {
            while (true) {
                cout << "Enter grade for subject " << i + 1 << " (0-100): ";

                if (cin >> student.grades[i] &&
                    student.grades[i] >= 0 &&
                    student.grades[i] <= 100) {
                    break;
                }

                cout << "Invalid grade. Please enter a number from 0 to 100.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            total += student.grades[i];
        }

        student.average = total / SUBJECTS_COUNT;
    }

    void printStudent(const Student& student) const {
        cout << "\nStudent ID: " << student.id
             << "\nName: " << student.name
             << "\nGrades: ";

        for (int i = 0; i < SUBJECTS_COUNT; i++) {
            cout << fixed << setprecision(2) << student.grades[i];

            if (i < SUBJECTS_COUNT - 1) {
                cout << ", ";
            }
        }

        cout << "\nAverage: " << fixed << setprecision(2)
             << student.average << "\n";
    }

public:
    StudentList() {
        head = nullptr;
    }

    // Release all dynamically allocated nodes.
    ~StudentList() {
        Node* current = head;

        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    void addStudent() {
        Student student;

        cout << "Enter Student ID: ";
        if (!(cin >> student.id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        if (findNode(student.id) != nullptr) {
            cout << "A student with this ID already exists.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Student Name: ";
        getline(cin, student.name);

        while (student.name.empty()) {
            cout << "Name cannot be empty. Enter the name: ";
            getline(cin, student.name);
        }

        readGrades(student);

        Node* newNode = new Node(student);

        if (head == nullptr) {
            head = newNode;
        } else {
            Node* current = head;

            while (current->next != nullptr) {
                current = current->next;
            }

            current->next = newNode;
        }

        cout << "Student added successfully.\n";
    }

    void displayStudents() const {
        if (isEmpty()) {
            cout << "No students found.\n";
            return;
        }

        Node* current = head;
        int count = 1;

        while (current != nullptr) {
            cout << "\n========== Student " << count << " ==========";
            printStudent(current->data);
            current = current->next;
            count++;
        }
    }

    void searchStudent() const {
        if (isEmpty()) {
            cout << "The student list is empty.\n";
            return;
        }

        string id;
        cout << "Enter Student ID to search: ";

        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        Node* result = findNode(id);

        if (result == nullptr) {
            cout << "Student not found.\n";
        } else {
            cout << "Student found:";
            printStudent(result->data);
        }
    }

    void updateStudent() {
        if (isEmpty()) {
            cout << "The student list is empty.\n";
            return;
        }

        string id;
        cout << "Enter Student ID to update: ";

        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        Node* studentNode = findNode(id);

        if (studentNode == nullptr) {
            cout << "Student not found.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter new name: ";
        getline(cin, studentNode->data.name);

        while (studentNode->data.name.empty()) {
            cout << "Name cannot be empty. Enter the name: ";
            getline(cin, studentNode->data.name);
        }

        cout << "Enter the new grades:\n";
        readGrades(studentNode->data);

        cout << "Student updated successfully.\n";
    }

    void deleteStudent() {
        if (isEmpty()) {
            cout << "The student list is empty.\n";
            return;
        }

        string id;
        cout << "Enter Student ID to delete: ";

        if (!(cin >> id)) {
            cout << "Invalid ID.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        Node* current = head;
        Node* previous = nullptr;

        while (current != nullptr && current->data.id != id) {
            previous = current;
            current = current->next;
        }

        if (current == nullptr) {
            cout << "Student not found.\n";
            return;
        }

        if (previous == nullptr) {
            head = current->next;
        } else {
            previous->next = current->next;
        }

        delete current;
        cout << "Student deleted successfully.\n";
    }

    void sortByAverage() {
        if (head == nullptr || head->next == nullptr) {
            cout << "Not enough students to sort.\n";
            return;
        }

        // Bubble Sort: highest average first.
        bool swapped;

        do {
            swapped = false;
            Node* current = head;

            while (current->next != nullptr) {
                if (current->data.average < current->next->data.average) {
                    Student temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                    swapped = true;
                }

                current = current->next;
            }
        } while (swapped);

        cout << "Students sorted by average (highest first).\n";
        displayStudents();
    }

    void sortByID() {
        if (head == nullptr || head->next == nullptr) {
            cout << "Not enough students to sort.\n";
            return;
        }

        // String IDs are sorted in lexicographical (dictionary) order.
        bool swapped;

        do {
            swapped = false;
            Node* current = head;

            while (current->next != nullptr) {
                if (current->data.id > current->next->data.id) {
                    Student temp = current->data;
                    current->data = current->next->data;
                    current->next->data = temp;
                    swapped = true;
                }

                current = current->next;
            }
        } while (swapped);

        cout << "Students sorted by ID (A-Z / smallest lexicographical first).\n";
        displayStudents();
    }

    void showTopStudent() const {
        if (isEmpty()) {
            cout << "No students found.\n";
            return;
        }

        Node* current = head;
        Node* topStudent = head;

        while (current != nullptr) {
            if (current->data.average > topStudent->data.average) {
                topStudent = current;
            }

            current = current->next;
        }

        cout << "Student with the highest average:";
        printStudent(topStudent->data);
    }
};

int readMenuChoice() {
    int choice;

    cout << "\n========== Student Management System ==========\n";
    cout << "1. Add Student\n";
    cout << "2. Display All Students\n";
    cout << "3. Search Student by ID\n";
    cout << "4. Update Student\n";
    cout << "5. Delete Student\n";
    cout << "6. Sort Students by Average\n";
    cout << "7. Sort Students by ID\n";
    cout << "8. Show Student with Highest Average\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";

    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1;
    }

    return choice;
}

int main() {
    StudentList students;
    int choice;

    do {
        choice = readMenuChoice();

        switch (choice) {
            case 1:
                students.addStudent();
                break;
            case 2:
                students.displayStudents();
                break;
            case 3:
                students.searchStudent();
                break;
            case 4:
                students.updateStudent();
                break;
            case 5:
                students.deleteStudent();
                break;
            case 6:
                students.sortByAverage();
                break;
            case 7:
                students.sortByID();
                break;
            case 8:
                students.showTopStudent();
                break;
            case 0:
                cout << "Thank you for using the system. Goodbye!\n";
                break;
            default:
                cout << "Invalid option. Please choose from the menu.\n";
        }
    } while (choice != 0);

    return 0;
}
