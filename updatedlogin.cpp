#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class Student {
private:
    int id, age, attendance;
    string name;

public:
    // Constructors
    Student();
    Student(int id, string name, int age, int attendance);

    // Getters
    int getId() const;
    string getName() const;
    int getAge() const;
    int getAttendance() const;

    // Setters
    void setAge(int age);
    void setAttendance(int attendance);

    // Display student info
    void display() const;

    // File handling functions
    void saveToFile(ofstream &file) const;
    static Student loadFromFile(ifstream &file);
};

// Student Management Class
class StudentManagement {
private:
    vector<Student> students;
    int studentID;
    const string filename;

public:
    StudentManagement();
    ~StudentManagement();

    void addStudent();
    void viewStudents() const;
    void saveStudents() const;
    void loadStudents();
    void menu();
};

// ---------------------- Student Class Definitions ----------------------

// Default Constructor
Student::Student() : id(0), name(""), age(0), attendance(0) {}

// Parameterized Constructor
Student::Student(int id, string name, int age, int attendance) {
    this->id = id;
    this->name = name;
    setAge(age);
    setAttendance(attendance);
}

// Getters
int Student::getId() const { return id; }
string Student::getName() const { return name; }
int Student::getAge() const { return age; }
int Student::getAttendance() const { return attendance; }

// Setters with validation
void Student::setAge(int age) {
    this->age = (age > 0) ? age : 0;
}

void Student::setAttendance(int attendance) {
    this->attendance = (attendance >= 0 && attendance <= 100) ? attendance : 0;
}

// Display Student Info
void Student::display() const {
    cout << "ID: " << id << ", Name: " << name
         << ", Age: " << age << ", Attendance: " << attendance << "%\n";
}

// Save student data to file
void Student::saveToFile(ofstream &file) const {
    file << id << "," << name << "," << age << "," << attendance << "\n";
}

// Load student data from file
Student Student::loadFromFile(ifstream &file) {
    int id, age, attendance;
    string name;
    char comma;
    if (file >> id >> comma && getline(file, name, ',') && file >> age >> comma >> attendance) {
        return Student(id, name, age, attendance);
    }
    return Student(); // Return empty student if read fails
}

// ---------------------- StudentManagement Class Definitions ----------------------

// Constructor
StudentManagement::StudentManagement() : studentID(1), filename("students.txt") {
    loadStudents();
}

// Destructor (saves students before program exit)
StudentManagement::~StudentManagement() {
    saveStudents();
}

// Add a student to the list
void StudentManagement::addStudent() {
    string name;
    int age, attendance;
    cout << "Enter Student Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Age: ";
    cin >> age;
    cout << "Enter Attendance (%): ";
    cin >> attendance;

    students.push_back(Student(studentID++, name, age, attendance));
    cout << "Student added successfully!\n";
}

// View all students
void StudentManagement::viewStudents() const {
    if (students.empty()) {
        cout << "No students available.\n";
        return;
    }
    for (const auto &s : students) {
        s.display();
    }
}

// Save students to file
void StudentManagement::saveStudents() const {
    ofstream file(filename);
    for (const auto &s : students) {
        s.saveToFile(file);
    }
}

// Load students from file
void StudentManagement::loadStudents() {
    ifstream file(filename);
    students.clear();
    while (file) {
        Student s = Student::loadFromFile(file);
        if (s.getId() != 0) {
            students.push_back(s);
            studentID = max(studentID, s.getId() + 1);
        }
    }
}

// Display menu options
void StudentManagement::menu() {
    int choice;
    do {
        cout << "\n1. Add Student\n2. View Students\n3. Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 3);
}

// ---------------------- Main Function ----------------------
int main() {
    StudentManagement sm;
    sm.menu();
    return 0;
}
           