#include <iostream>
#include <string>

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

int main() {
    Student student{101, "Sample Student", "Computer Science"};

    cout << "=== Student Portal ===\n";
    displayStudent(student);

    return 0;
}