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

bool isValidStudent(const Student& s) {
    return s.id > 0 && !s.name.empty() && !s.department.empty();
}

bool isStrongPassword(const string& password) {
    return password.length() >= 8;
}

bool isValidEmail(const string& email) {
    size_t at = email.find('@');
    size_t dot = email.find('.', at);

    return at != string::npos &&
           dot != string::npos &&
           at > 0 &&
           dot > at + 1 &&
           dot < email.length() - 1;
}

bool authenticate(
    const LoginCredentials& credentials,
    const string& username,
    const string& password
) {
    return username == credentials.username &&
           password == credentials.password &&
           isStrongPassword(password);
}

bool loginWithAttempts(
    const LoginCredentials& credentials,
    const string& username,
    const string& password,
    int maxAttempts
) {
    for (int attempt = 1; attempt <= maxAttempts; attempt++) {
        if (authenticate(credentials, username, password)) {
            cout << "Authentication successful on attempt "
                 << attempt << ".\n";
            return true;
        }
    }

    return false;
}

void logout(bool& loggedIn) {
    loggedIn = false;
    cout << "User logged out successfully.\n";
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

void displayStudentProfile(const Student& student) {
    cout << "\n=== Student Profile ===\n";
    cout << "ID: " << student.id << '\n';
    cout << "Name: " << student.name << '\n';
    cout << "Department: " << student.department << '\n';
    cout << "Email: " << student.email << '\n';
    cout << "Status: "
         << (student.enrolled ? "Active" : "Inactive") << '\n';
}

bool updateStudentEmail(Student& student, const string& email) {
    if (!isValidEmail(email)) {
        return false;
    }

    student.email = email;
    return true;
}

bool updateStudentName(Student& student, const string& name) {
    if (name.empty()) {
        return false;
    }

    student.name = name;
    return true;
}

void displayDashboard(const vector<Student>& students) {
    int active = 0;

    map<string, int> departments;

    for (const Student& student : students) {
        if (student.enrolled) {
            active++;
        }

        departments[student.department]++;
    }

    cout << "\n=== Dashboard ===\n";
    cout << "Total students: " << students.size() << '\n';
    cout << "Active students: " << active << '\n';
    cout << "Departments: " << departments.size() << '\n';
}

void displayPortalSettings(const PortalSettings& settings) {
    cout << "\n=== Portal Settings ===\n";
    cout << "Notifications: "
         << (settings.notificationsEnabled ? "Enabled" : "Disabled")
         << '\n';
    cout << "Language: " << settings.language << '\n';
    cout << "Dark mode: "
         << (settings.darkMode ? "Enabled" : "Disabled")
         << '\n';
}

bool changeLanguage(
    PortalSettings& settings,
    const string& language
) {
    if (language.empty()) {
        return false;
    }

    settings.language = language;
    return true;
}

int main() {
    cout << "=== Student Portal ===\n";

    LoginCredentials admin{"admin", "portal123"};

    if (!loginWithAttempts(admin, "admin", "portal123", 3)) {
        cout << "Login failed.\n";
        return 0;
    }

    vector<Student> students = {
        {101, "Sample Student", "Computer Science", true,
         "sample@student.edu"},
        {102, "Alex Student", "Information Technology", true,
         "alex@student.edu"},
        {103, "Taylor Student", "Software Engineering", false,
         "taylor@student.edu"}
    };

    PortalSettings settings{false, "English", false};

    displayDashboard(students);
    displayPortalSettings(settings);

    if (changeLanguage(settings, "English")) {
        cout << "Language preference saved.\n";
    }

    displayPortalSettings(settings);

    Student student;

    if (findStudentById(students, 102, student)) {
        updateStudentEmail(student, "alex.updated@student.edu");
        updateStudentName(student, "Alex Updated");
        displayStudentProfile(student);
    }

    bool loggedIn = true;
    logout(loggedIn);

    cout << "Session status: "
         << (loggedIn ? "Active" : "Inactive") << '\n';

    return 0;
}