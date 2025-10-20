// ----------------------------
// Add, Update, and Delete Module
// By Allah Ditta
// ----------------------------

#include <iostream>
#include <vector>
#include <cstring>  // For strcmp
using namespace std;

struct Student {
    char name[50];
    char rollNumber[20];
    char department[50];
    char contactInfo[100];
    float gpa;
};

vector<Student> students;

// Helper function to check if roll number is unique
bool isRollUnique(const char* roll) {
    for (size_t i = 0; i < students.size(); ++i) {
        if (strcmp(students[i].rollNumber, roll) == 0) {
            return false;
        }
    }
    return true;
}

// ✅ Function to add a new student record with validation
void addStudent() {
    Student s;
    cout << "Enter Name: ";
    cin.getline(s.name, 50);
    cout << "Enter Roll Number: ";
    cin.getline(s.rollNumber, 20);

    // Validation: Check if roll is unique and not empty
    if (strlen(s.rollNumber) == 0 || !isRollUnique(s.rollNumber)) {
        cout << "Error: Roll number must be unique and non-empty!" << endl;
        return;
    }

    cout << "Enter Department: ";
    cin.getline(s.department, 50);
    cout << "Enter Contact Info: ";
    cin.getline(s.contactInfo, 100);
    cout << "Enter GPA (0.0 - 4.0): ";
    cin >> s.gpa;
    cin.ignore(); // Clear input buffer

    // GPA Validation
    if (s.gpa < 0.0 || s.gpa > 4.0) {
        cout << "Error: GPA must be between 0.0 and 4.0!" << endl;
        return;
    }

    students.push_back(s);
    cout << "✅ Student added successfully!\n";
}

// ✅ Function to update existing student data
void updateStudent() {
    char roll[20];
    cout << "Enter Roll Number to update: ";
    cin.getline(roll, 20);

    for (size_t i = 0; i < students.size(); ++i) {
        if (strcmp(students[i].rollNumber, roll) == 0) {
            cout << "Enter new Name: ";
            cin.getline(students[i].name, 50);
            cout << "Enter new Department: ";
            cin.getline(students[i].department, 50);
            cout << "Enter new Contact Info: ";
            cin.getline(students[i].contactInfo, 100);
            cout << "Enter new GPA (0.0 - 4.0): ";
            cin >> students[i].gpa;
            cin.ignore();

            if (students[i].gpa < 0.0 || students[i].gpa > 4.0) {
                cout << "Error: GPA must be between 0.0 and 4.0!" << endl;
                return;
            }

            cout << "✅ Student record updated successfully!\n";
            return;
        }
    }
    cout << "❌ Student with this roll number not found!\n";
}

// ✅ Function to delete a student record
void deleteStudent() {
    char roll[20];
    cout << "Enter Roll Number to delete: ";
    cin.getline(roll, 20);

    for (size_t i = 0; i < students.size(); ++i) {
        if (strcmp(students[i].rollNumber, roll) == 0) {
            students.erase(students.begin() + i);
            cout << "✅ Student record deleted successfully!\n";
            return;
        }
    }
    cout << "❌ Student with this roll number not found!\n";
}
