#include <iostream>
#include <vector>
#include <cstring>  // For strcmp and strstr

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

// Implement functions to add new student records with validation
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
    cout << "Enter GPA (0.0-4.0): ";
    cin >> s.gpa;
    cin.ignore();  // Clear newline
    // Validation: GPA between 0 and 4
    if (s.gpa < 0.0 || s.gpa > 4.0) {
        cout << "Error: GPA must be between 0.0 and 4.0!" << endl;
        return;
    }
    students.push_back(s);
    cout << "Student added!" << endl;
}

// Implement functionality to update existing student data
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
            cout << "Enter new GPA (0.0-4.0): ";
            cin >> students[i].gpa;
            cin.ignore();
            if (students[i].gpa < 0.0 || students[i].gpa > 4.0) {
                cout << "Error: GPA must be between 0.0 and 4.0!" << endl;
                return;
            }
            cout << "Student updated!" << endl;
            return;
        }
    }
    cout << "Not found!" << endl;
}

// Implement functionality to delete existing student data
void deleteStudent() {
    char roll[20];
    cout << "Enter Roll Number to delete: ";
    cin.getline(roll, 20);
    for (size_t i = 0; i < students.size(); ++i) {
        if (strcmp(students[i].rollNumber, roll) == 0) {
            students.erase(students.begin() + i);
            cout << "Student deleted!" << endl;
            return;
        }
    }
    cout << "Not found!" << endl;
}

// Implement record viewing (all and specific student)
void viewAll() {
    if (students.empty()) {
        cout << "No records!" << endl;
        return;
    }
    cout << "Name\tRoll\tDept\tGPA\tContact" << endl;
    for (size_t i = 0; i < students.size(); ++i) {
        cout << students[i].name << "\t" << students[i].rollNumber << "\t" << students[i].department << "\t" << students[i].gpa << "\t" << students[i].contactInfo << endl;
    }
}

void viewSpecific() {
    char roll[20];
    cout << "Enter Roll Number: ";
    cin.getline(roll, 20);
    for (size_t i = 0; i < students.size(); ++i) {
        if (strcmp(students[i].rollNumber, roll) == 0) {
            cout << "Name: " << students[i].name << endl;
            cout << "Roll: " << students[i].rollNumber << endl;
            cout << "Dept: " << students[i].department << endl;
            cout << "GPA: " << students[i].gpa << endl;
            cout << "Contact: " << students[i].contactInfo << endl;
            return;
        }
    }
    cout << "Not found!" << endl;
}

// Develop searching and sorting functionalities
void searchStudent() {
    int choice;
    cout << "Search by: 1. Name 2. Dept: ";
    cin >> choice;
    cin.ignore();
    char query[50];
    cout << "Enter term: ";
    cin.getline(query, 50);
    for (size_t i = 0; i < students.size(); ++i) {
        char* field = (choice == 1) ? students[i].name : students[i].department;
        if (strstr(field, query) != nullptr) {
            cout << students[i].name << "\t" << students[i].rollNumber << "\t" << students[i].department << "\t" << students[i].gpa << "\t" << students[i].contactInfo << endl;
        }
    }
}

void sortStudents() {
    int choice;
    cout << "Sort by: 1. GPA 2. Roll: ";
    cin >> choice;
    if (choice == 1) {
        // Bubble sort GPA descending
        for (size_t i = 0; i < students.size() - 1; ++i) {
            for (size_t j = 0; j < students.size() - i - 1; ++j) {
                if (students[j].gpa < students[j + 1].gpa) {
                    Student temp = students[j];
                    students[j] = students[j + 1];
                    students[j + 1] = temp;
                }
            }
        }
    } else {
        // Bubble sort roll ascending
        for (size_t i = 0; i < students.size() - 1; ++i) {
            for (size_t j = 0; j < students.size() - i - 1; ++j) {
                if (strcmp(students[j].rollNumber, students[j + 1].rollNumber) > 0) {
                    Student temp = students[j];
                    students[j] = students[j + 1];
                    students[j + 1] = temp;
                }
            }
        }
    }
    cout << "Sorted!" << endl;
}

int main() {
    int choice;
    while (true) {
        cout << "\nStudent Management System\n";
        cout << "1. Add Student\n";
        cout << "2. Update Student\n";
        cout << "3. Delete Student\n";
        cout << "4. View All Students\n";
        cout << "5. View Specific Student\n";
        cout << "6. Search Students\n";
        cout << "7. Sort Students\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();  // Clear newline for getline
        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                updateStudent();
                break;
            case 3:
                deleteStudent();
                break;
            case 4:
                viewAll();
                break;
            case 5:
                viewSpecific();
                break;
            case 6:
                searchStudent();
                break;
            case 7:
                sortStudents();
                break;
            case 8:
                cout << "Exiting..." << endl;
                return 0;
            default:
                cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}
