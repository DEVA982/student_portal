#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Student {
    int id;
    string name;
    string department;
};

bool isValidStudent(const Student& student) {
    return student.id > 0 &&
           !student.name.empty() &&
           !student.department.empty();
}

void displayStudent(const Student& student) {
    if (!isValidStudent(student)) {
        cout << "Invalid student record.\n";
        return;
    }

    cout << "Student ID: " << student.id << '\n';
    cout << "Name: " << student.name << '\n';
    cout << "Department: " << student.department << '\n';
}

bool findStudentById(const vector<Student>& students, int id, Student& result) {
    for (const Student& student : students) {
        if (student.id == id) {
            result = student;
            return true;
        }
    }

    return false;
}

void displayAllStudents(const vector<Student>& students) {
    cout << "\n=== Registered Students ===\n";

    for (const Student& student : students) {
        cout << student.id << " - "
             << student.name << " - "
             << student.department << '\n';
    }
}
void displayStudentsByDepartment(
    const vector<Student>& students,
    const string& department
) {
    cout << "\n=== Students in " << department << " ===\n";

    bool found = false;

    for (const Student& student : students) {
        if (student.department == department) {
            cout << student.id << " - "
                 << student.name << '\n';
            found = true;
        }
    }

    if (!found) {
        cout << "No students found in this department.\n";
    }
}

int main() {
    vector<Student> students = {
        {101, "Sample Student", "Computer Science"},
        {102, "Alex Student", "Information Technology"},
        {103, "Taylor Student", "Software Engineering"}
    };

    cout << "=== Student Portal ===\n";

    displayAllStudents(students);
    displayStudentsByDepartment(students, "Computer Science");

    Student selectedStudent;

    if (findStudentById(students, 102, selectedStudent)) {
        cout << "\n=== Selected Student ===\n";
        displayStudent(selectedStudent);
    } else {
        cout << "Student not found.\n";
    }

    return 0;
}