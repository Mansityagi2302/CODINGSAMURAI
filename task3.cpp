#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

const int MAX_STUDENTS = 100;

struct Student {
    int rollno;
    char name[50];
    float marks;
};

Student students[MAX_STUDENTS];
int count = 0;

void addStudent() {
    if (count >= MAX_STUDENTS) {
        cout << "Student list is FULL.\n";
        return;
    }

    int roll;
    cout << "Enter roll number: ";
    if (!(cin >> roll)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input for roll number.\n";
        return;
    }

    // Check for duplicate roll number
    for (int i = 0; i < count; i++) {
        if (students[i].rollno == roll) {
            cout << "Roll number already exists. Try again.\n";
            return;
        }
    }

    students[count].rollno = roll;
    cin.ignore();  // Clear newline

    cout << "Enter name: ";
    cin.getline(students[count].name, 50);

    cout << "Enter marks: ";
    if (!(cin >> students[count].marks)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input for marks.\n";
        return;
    }

    count++;
    cout << "Student added successfully!\n";
}

void displayStudents() {
    if (count == 0) {
        cout << "No students to display.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        cout << "\n--- Student " << (i + 1) << " ---\n";
        cout << "Roll number: " << students[i].rollno << endl;
        cout << "Name: " << students[i].name << endl;
        cout << "Marks: " << students[i].marks << endl;
    }
}

void updateStudent() {
    if (count == 0) {
        cout << "No students to update.\n";
        return;
    }

    int roll;
    cout << "Enter roll number of student to update: ";
    if (!(cin >> roll)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input.\n";
        return;
    }
    cin.ignore();

    for (int i = 0; i < count; i++) {
        if (students[i].rollno == roll) {
            cout << "Enter new name: ";
            cin.getline(students[i].name, 50);

            cout << "Enter new marks: ";
            if (!(cin >> students[i].marks)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input for marks.\n";
                return;
            }

            cout << "Student record updated.\n";
            return;
        }
    }

    cout << "Student with roll number " << roll << " not found.\n";
}

void deleteStudent() {
    if (count == 0) {
        cout << "No students to delete.\n";
        return;
    }

    int roll;
    cout << "Enter roll number of student to delete: ";
    if (!(cin >> roll)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        if (students[i].rollno == roll) {
            for (int j = i; j < count - 1; j++) {
                students[j] = students[j + 1];
            }
            count--;
            cout << "Student deleted successfully.\n";
            return;
        }
    }

    cout << "Student with roll number " << roll << " not found.\n";
}

void saveToFile() {
    ofstream out("students.txt");
    if (!out) {
        cout << "Error opening file for writing.\n";
        return;
    }

    for (int i = 0; i < count; i++) {
        out << students[i].rollno << endl;
        out << students[i].name << endl;
        out << students[i].marks << endl;
    }

    out.close();
    cout << "Data saved to file successfully.\n";
}

void loadFromFile() {
    ifstream in("students.txt");
    if (!in) {
        cout << "No saved data found. Starting with an empty student list.\n";
        return;
    }

    count = 0;
    while (in >> students[count].rollno) {
        in.ignore(); // ignore newline after roll number
        in.getline(students[count].name, 50);
        in >> students[count].marks;
        in.ignore();
        count++;
        if (count >= MAX_STUDENTS) break;
    }

    in.close();
}

int main() {
    loadFromFile();

    int choice;
    do {
        cout << "\n=== Student Management System ===\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Update Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: 
                saveToFile(); 
                cout << "Exiting... Goodbye!\n"; 
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 5);

    return 0;
}

