#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Student {
    int id;
    string name;
    string department;
};

void displayStudent(const Student& student) {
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

int main() {
    vector<Student> students = {
        {101, "Sample Student", "Computer Science"},
        {102, "Alex Student", "Information Technology"},
        {103, "Taylor Student", "Software Engineering"}
    };

    cout << "=== Student Portal ===\n";

    Student selectedStudent;

    if (findStudentById(students, 102, selectedStudent)) {
        displayStudent(selectedStudent);
    } else {
        cout << "Student not found.\n";
    }

    return 0;
}