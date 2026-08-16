#include <iostream>
#include <string>
#include <vector>
#include <map>

using namespace std;

struct Student {
    int id;
    string name;
    string department;
    bool enrolled;
    string email;
};

struct LoginCredentials {
    string username;
    string password;
};

struct PortalSettings {
    bool notificationsEnabled;
    string language;
    bool darkMode;
};

bool isValidStudent(const Student& student) {
    return student.id > 0 &&
           !student.name.empty() &&
           !student.department.empty();
}

bool isStrongPassword(const string& password) {
    return password.length() >= 8;
}

bool isValidEmail(const string& email) {
    size_t atPosition = email.find('@');
    size_t dotPosition = email.find('.', atPosition);

    return atPosition != string::npos &&
           dotPosition != string::npos &&
           atPosition > 0 &&
           dotPosition > atPosition + 1 &&
           dotPosition < email.length() - 1;
}

bool authenticate(
    const LoginCredentials& credentials,
    const string& username,
    const string& password
) {
    if (username.empty() ||
        password.empty() ||
        !isStrongPassword(password)) {
        return false;
    }

    return credentials.username == username &&
           credentials.password == password;
}

bool loginWithAttempts(
    const LoginCredentials& credentials,
    const string& username,
    const string& password,
    int maxAttempts
) {
    int attempts = 0;

    while (attempts < maxAttempts) {
        attempts++;

        if (authenticate(credentials, username, password)) {
            cout << "Authentication successful on attempt "
                 << attempts << ".\n";
            return true;
        }
    }

    cout << "Maximum login attempts exceeded.\n";
    return false;
}

void logout(bool& loggedIn) {
    loggedIn = false;
    cout << "User logged out successfully.\n";
}

void displayStudent(const Student& student) {
    if (!isValidStudent(student)) {
        cout << "Invalid student record.\n";
        return;
    }

    cout << "Student ID: " << student.id << '\n';
    cout << "Name: " << student.name << '\n';
    cout << "Department: " << student.department << '\n';
    cout << "Enrollment: "
         << (student.enrolled ? "Active" : "Inactive") << '\n';
}

void displayStudentProfile(const Student& student) {
    cout << "\n=== Student Profile ===\n";
    cout << "ID: " << student.id << '\n';
    cout << "Name: " << student.name << '\n';
    cout << "Department: " << student.department << '\n';
    cout << "Email: " << student.email << '\n';
    cout << "Status: "
         << (student.enrolled ? "Active" : "Inactive") << '\n';

    cout << "Email validation: "
         << (isValidEmail(student.email) ? "Valid" : "Invalid")
         << '\n';
}

bool updateStudentEmail(
    Student& student,
    const string& newEmail
) {
    if (!isValidEmail(newEmail)) {
        return false;
    }

    student.email = newEmail;
    return true;
}

bool updateStudentName(
    Student& student,
    const string& newName
) {
    if (newName.empty()) {
        return false;
    }

    student.name = newName;
    return true;
}

void displayProfileSummary(const Student& student) {
    cout << "\n=== Profile Summary ===\n";
    cout << "Student: " << student.name << '\n';
    cout << "Department: " << student.department << '\n';
    cout << "Account status: "
         << (student.enrolled ? "Active" : "Inactive") << '\n';
    cout << "Contact: " << student.email << '\n';
}

bool findStudentById(
    const vector<Student>& students,
    int id,
    Student& result
) {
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
             << student.department << " - "
             << (student.enrolled ? "Active" : "Inactive")
             << '\n';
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

void displayDashboardOverview(
    const vector<Student>& students
) {
    int activeStudents = 0;
    int inactiveStudents = 0;

    for (const Student& student : students) {
        if (student.enrolled) {
            activeStudents++;
        } else {
            inactiveStudents++;
        }
    }

    cout << "\n=== Dashboard Overview ===\n";
    cout << "Total students: " << students.size() << '\n';
    cout << "Active students: " << activeStudents << '\n';
    cout << "Inactive students: " << inactiveStudents << '\n';
    cout << "Portal status: Operational\n";
}

void displayDepartmentStatistics(
    const vector<Student>& students
) {
    map<string, int> departmentCount;

    for (const Student& student : students) {
        departmentCount[student.department]++;
    }

    cout << "\n=== Department Statistics ===\n";

    for (const auto& entry : departmentCount) {
        cout << entry.first << ": "
             << entry.second << " student(s)\n";
    }
}

void displayDashboardStatus(
    const vector<Student>& students
) {
    bool allRecordsValid = true;

    for (const Student& student : students) {
        if (!isValidStudent(student)) {
            allRecordsValid = false;
            break;
        }
    }

    cout << "\n=== Dashboard Status ===\n";

    if (students.empty()) {
        cout << "Status: Warning\n";
        cout << "Message: No student records available.\n";
    } else if (allRecordsValid) {
        cout << "Status: Healthy\n";
        cout << "Message: All student records are valid.\n";
    } else {
        cout << "Status: Warning\n";
        cout << "Message: Invalid student records detected.\n";
    }
}

void displayDashboardSummary(
    const vector<Student>& students
) {
    int activeStudents = 0;
    int inactiveStudents = 0;

    map<string, int> departmentCount;

    for (const Student& student : students) {
        if (student.enrolled) {
            activeStudents++;
        } else {
            inactiveStudents++;
        }

        departmentCount[student.department]++;
    }

    cout << "\n=== Dashboard Summary ===\n";
    cout << "Total students: " << students.size() << '\n';
    cout << "Active students: " << activeStudents << '\n';
    cout << "Inactive students: " << inactiveStudents << '\n';
    cout << "Departments: " << departmentCount.size() << '\n';
}

void displayPortalSettings(
    const PortalSettings& settings
) {
    cout << "\n=== Portal Settings ===\n";
    cout << "Notifications: "
         << (settings.notificationsEnabled
             ? "Enabled"
             : "Disabled") << '\n';

    cout << "Language: "
         << settings.language << '\n';

    cout << "Dark mode: "
         << (settings.darkMode
             ? "Enabled"
             : "Disabled") << '\n';
}

void updateNotificationPreference(
    PortalSettings& settings,
    bool enabled
) {
    settings.notificationsEnabled = enabled;

    cout << "\nNotification preference changed to: "
         << (enabled ? "Enabled" : "Disabled")
         << '\n';
}

int main() {
    cout << "=== Student Portal ===\n";

    LoginCredentials admin{"admin", "portal123"};

    string username = "admin";
    string password = "portal123";

    if (!isStrongPassword(password)) {
        cout << "Password does not meet minimum requirements.\n";
        return 0;
    }

    bool loggedIn = loginWithAttempts(
        admin,
        username,
        password,
        3
    );

    if (!loggedIn) {
        cout << "Login failed.\n";
        return 0;
    }

    cout << "Login successful.\n";

    vector<Student> students = {
        {101, "Sample Student", "Computer Science", true,
         "sample@student.edu"},

        {102, "Alex Student", "Information Technology", true,
         "alex@student.edu"},

        {103, "Taylor Student", "Software Engineering", false,
         "taylor@student.edu"}
    };

    PortalSettings settings{
        true,
        "English",
        false
    };

    displayDashboardOverview(students);
    displayDepartmentStatistics(students);
    displayDashboardStatus(students);
    displayDashboardSummary(students);

    displayPortalSettings(settings);

    updateNotificationPreference(settings, false);

    displayPortalSettings(settings);

    displayAllStudents(students);

    displayStudentsByDepartment(
        students,
        "Computer Science"
    );

    Student selectedStudent;

    if (findStudentById(students, 102, selectedStudent)) {
        cout << "\n=== Selected Student ===\n";

        displayStudent(selectedStudent);
        displayStudentProfile(selectedStudent);

        updateStudentEmail(
            selectedStudent,
            "alex.updated@student.edu"
        );

        updateStudentName(
            selectedStudent,
            "Alex Updated"
        );

        displayStudentProfile(selectedStudent);
        displayProfileSummary(selectedStudent);
    }

    logout(loggedIn);

    cout << "Session status: "
         << (loggedIn ? "Active" : "Inactive") << '\n';

    return 0;
}