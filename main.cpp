//just work inside this file
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Student {
    string name;
    int rollNumber;
    string department;
    float gpa;
    string contact;
};

// Global vector to store all student records in memory
vector<Student> students;

// File to store data
const string filename = "students.txt";

// ----------------------------------------------------------
// Function declarations
void loadFromFile();
void saveToFile();
bool isRollUnique(int roll);
void addStudent();
void viewAllStudents();
void viewStudentByRoll();
void updateStudent();
void deleteStudent();
void searchStudent();
void sortRecords();

// ----------------------------------------------------------
int main() {
    loadFromFile();
    int choice;

    do {
        cout << "\n===== Student Record Management System =====\n";
        cout << "1. Add New Student\n";
        cout << "2. View All Students\n";
        cout << "3. View Student by Roll Number\n";
        cout << "4. Update Student Information\n";
        cout << "5. Delete Student Record\n";
        cout << "6. Search Student\n";
        cout << "7. Sort Records\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewAllStudents(); break;
            case 3: viewStudentByRoll(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: searchStudent(); break;
            case 7: sortRecords(); break;
            case 8: saveToFile(); cout << "Exiting... Data saved.\n"; break;
            default: cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 8);

    return 0;
}

// ----------------------------------------------------------
// Load data from file
void loadFromFile() {
    ifstream file(filename);
    if (!file) return; // no file yet

    Student s;
    while (file >> s.rollNumber) {
        file.ignore();
        getline(file, s.name);
        getline(file, s.department);
        file >> s.gpa;
        file.ignore();
        getline(file, s.contact);
        students.push_back(s);
    }
    file.close();
}

// Save all records to file
void saveToFile() {
    ofstream file(filename);
    for (auto &s : students) {
        file << s.rollNumber << "\n"
             << s.name << "\n"
             << s.department << "\n"
             << s.gpa << "\n"
             << s.contact << "\n";
    }
    file.close();
}

// ----------------------------------------------------------
// Check if roll number already exists
bool isRollUnique(int roll) {
    for (auto &s : students)
        if (s.rollNumber == roll)
            return false;
    return true;
}

// ----------------------------------------------------------
// Add new student
void addStudent() {
    Student s;
    cout << "\nEnter Roll Number: ";
    cin >> s.rollNumber;
    if (!isRollUnique(s.rollNumber)) {
        cout << "Error: Roll number already exists!\n";
        return;
    }

    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, s.name);
    cout << "Enter Department: ";
    getline(cin, s.department);
    cout << "Enter GPA: ";
    cin >> s.gpa;
    cin.ignore();
    cout << "Enter Contact Info: ";
    getline(cin, s.contact);

    students.push_back(s);
    cout << "Student added successfully!\n";
    saveToFile();
}

// ----------------------------------------------------------
// View all student records
void viewAllStudents() {
    if (students.empty()) {
        cout << "No records found!\n";
        return;
    }

    cout << left << setw(10) << "Roll"
         << setw(20) << "Name"
         << setw(15) << "Department"
         << setw(10) << "GPA"
         << setw(20) << "Contact" << "\n";
    cout << string(75, '-') << "\n";

    for (auto &s : students) {
        cout << left << setw(10) << s.rollNumber
             << setw(20) << s.name
             << setw(15) << s.department
             << setw(10) << s.gpa
             << setw(20) << s.contact << "\n";
    }
}

// ----------------------------------------------------------
// View specific student
void viewStudentByRoll() {
    int roll;
    cout << "Enter Roll Number: ";
    cin >> roll;

    for (auto &s : students) {
        if (s.rollNumber == roll) {
            cout << "\nName: " << s.name
                 << "\nDepartment: " << s.department
                 << "\nGPA: " << s.gpa
                 << "\nContact: " << s.contact << "\n";
            return;
        }
    }
    cout << "Student not found!\n";
}

// ----------------------------------------------------------
// Update student
void updateStudent() {
    int roll;
    cout << "Enter Roll Number to update: ";
    cin >> roll;

    for (auto &s : students) {
        if (s.rollNumber == roll) {
            cout << "\nUpdating record for " << s.name << "\n";
            cout << "Enter new GPA: ";
            cin >> s.gpa;
            cin.ignore();
            cout << "Enter new Contact Info: ";
            getline(cin, s.contact);
            cout << "Record updated successfully!\n";
            saveToFile();
            return;
        }
    }
    cout << "Student not found!\n";
}

// ----------------------------------------------------------
// Delete student
void deleteStudent() {
    int roll;
    cout << "Enter Roll Number to delete: ";
    cin >> roll;

    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->rollNumber == roll) {
            students.erase(it);
            cout << "Record deleted successfully!\n";
            saveToFile();
            return;
        }
    }
    cout << "Student not found!\n";
}

// ----------------------------------------------------------
// Search students
void searchStudent() {
    int choice;
    cout << "\nSearch by: 1. Name  2. Department\nEnter choice: ";
    cin >> choice;
    cin.ignore();
    string keyword;
    bool found = false;

    if (choice == 1) {
        cout << "Enter Name to search: ";
        getline(cin, keyword);
        for (auto &s : students)
            if (s.name == keyword) {
                cout << s.rollNumber << " - " << s.name << " (" << s.department << ")\n";
                found = true;
            }
    } else if (choice == 2) {
        cout << "Enter Department to search: ";
        getline(cin, keyword);
        for (auto &s : students)
            if (s.department == keyword) {
                cout << s.rollNumber << " - " << s.name << " (" << s.department << ")\n";
                found = true;
            }
    } else {
        cout << "Invalid choice!\n";
        return;
    }

    if (!found) cout << "No matching records found!\n";
}

// ----------------------------------------------------------
// Sort records
void sortRecords() {
    int choice;
    cout << "\nSort by: 1. GPA  2. Roll Number\nEnter choice: ";
    cin >> choice;

    if (choice == 1) {
        sort(students.begin(), students.end(),
             [](Student a, Student b) { return a.gpa > b.gpa; });
        cout << "Records sorted by GPA (descending).\n";
    } else if (choice == 2) {
        sort(students.begin(), students.end(),
             [](Student a, Student b) { return a.rollNumber < b.rollNumber; });
        cout << "Records sorted by Roll Number.\n";
    } else {
        cout << "Invalid choice!\n";
        return;
    }

    saveToFile();
}
