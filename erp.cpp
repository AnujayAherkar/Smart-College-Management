#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <limits> 

using namespace std;

class UserAuth {
public:
    bool login();
    void registration();
    void forgotPassword();
};

bool UserAuth::login() {
    string userID, password, id, pass;
    bool isFound = false;

    cout << "\n\t\t\t Please Enter Your USERNAME and PASSWORD: \n";
    cout << "\t\t\t USERNAME: ";
    cin >> userID;
    cout << "\t\t\t PASSWORD: ";
    cin >> password;

    ifstream input("records.txt");
    if (!input) {
        cout << "\n NO USERS REGISTERED, PLEASE REGISTER FIRST: !! \n";
        return false;
    }

    while (input >> id >> pass) {
        if (id == userID && pass == password) {
            isFound = true;
            break;
        }
    }
    input.close();

    if (isFound) {
        cout << "\n LOGIN SUCCESSFUL! WELCOME .. :))" << userID << "!\n";
        return true;
    } else {
        cout << "\n LOGIN FAILED! Incorrect USERNAME or PASSWORD....!!| or YOU HAVEN'T YET REGISTERED , PLEASE REGISTER :( \n";
        return false;
    }
}

void UserAuth::registration() {
    string ruserID, rPassword;

    cout << "\n\t\t\t Enter a NEW USERNAME: ";
    cin >> ruserID;
    cout << "\n\t\t\t Enter a NEW PASSWORD: ";
    cin >> rPassword;

    // Check if username already exists
    ifstream check("records.txt");
    string id, pass;
    while (check >> id >> pass) {
        if (id == ruserID) {
            cout << "\n USERNAME already EXISTS. Please CHOOSE Another.\n";
            check.close();
            return;
        }
    }
    check.close();

    ofstream f1("records.txt", ios::app);
    f1 << ruserID << ' ' << rPassword << endl;
    f1.close();

    cout << "\n REGISTRATION SUCCESSFUL! You Can Now lOG IN..... :)) \n";
}

void UserAuth::forgotPassword() {
    int option;
    cout << "\n\t\t\t Forgot Your Password?\n";
    cout << " 1. Search For Your ACCOUNT By USERNAME\n";
    cout << " 2. Go back to --MAIN MENU--\n";
    cout << "\t\t Enter YOUR CHOICE\n";
    cin >> option;

    switch (option) {
        case 1: {
            string suserID, sID, sPASS;
            bool isFound = false;

            cout << "\n Enter your USERNAME: ";
            cin >> suserID;

            ifstream f2("records.txt");
            if (!f2) {
                cout << "\n No users REGISTERED yet.\n";
                return;
            }

            while (f2 >> sID >> sPASS) {
                if (sID == suserID) {
                    isFound = true;
                    cout << "\n ACCOUNT FOUND! Your PASSWORD IS: " << sPASS << endl;
                    break;
                }
            }
            f2.close();

            if (!isFound) {
                cout << "\n No account FOUND with that USERNAME.\n";
            }
            break;
        }
        case 2:
            return;
        default:
            cout << "\n INVALID CHOICE! Try Again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

class Student {
private:
    int id, age, attendance;
    string name;
    
public:
    Student() : id(0), name(""), age(0), attendance(0) {}
    Student(int id, string name, int age, int attendance);
    
    int getId() const { return id; }
    string getName() const { return name; }
    int getAge() const { return age; }
    int getAttendance() const { return attendance; }
    
    void setAge(int age);
    void setAttendance(int attendance);
    
    void display() const;
    void saveToFile(ofstream &file) const;
    static Student loadFromFile(ifstream &file);
};

Student::Student(int id, string name, int age, int attendance) : 
    id(id), name(name) {
    setAge(age);
    setAttendance(attendance);
}

void Student::setAge(int age) {
    this->age = (age > 0) ? age : 0;
}

void Student::setAttendance(int attendance) {
    this->attendance = (attendance >= 0 && attendance <= 100) ? attendance : 0;
}

void Student::display() const {
    cout<<"\n"<<endl;
    cout << "ID: " << id<<endl;
    cout << "NAME: " << name<<endl;
    cout << "AGE: " << age <<endl;
     cout<< "ATTENDANCE (%): " << attendance <<endl;
}

void Student::saveToFile(ofstream &file) const {
    file << id << "," << name << "," << age << "," << attendance << "\n";
}

Student Student::loadFromFile(ifstream &file) {
    int id, age, attendance;
    string name;
    char comma;
    
    if (file >> id >> comma && comma == ',' &&
        getline(file, name, ',') && 
        file >> age >> comma && comma == ',' &&
        file >> attendance) {
        return Student(id, name, age, attendance);
    }
    return Student();
}

class StudentManagement {
private:
    vector<Student> students;
    int studentID;
    const string filename;
    
public:
    StudentManagement() : studentID(1), filename("students.txt") {
        loadStudents();
    }
    
    ~StudentManagement() {
        saveStudents();
    }
    
    void addStudent();
    void viewStudents() const;
    void saveStudents() const;
    void loadStudents();
    void menu();
};

void StudentManagement::addStudent() {
    string name;
    int age, attendance;
    
    cout << "ENTER STUDENT NAME: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);
    
    cout << "ENTER AGE: (ENTER POSITIVE INTEGER) ";
    while (!(cin >> age) || age <= 0) {
        cout << "Invalid age. Please enter a positive number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    
    cout << "Enter ATTENDANCE(%): ";
    while (!(cin >> attendance) || attendance < 0 || attendance > 100) {
        cout << "INVALID ATTENDANCE. Please enter a value between 0-100: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    students.push_back(Student(studentID++, name, age, attendance));
    cout << "STUDENT ADDED SUCCESSFULLY....!!!!\n";
}

void StudentManagement::viewStudents() const {
    if (students.empty()) {
        cout << "NO STUDENT AVAILABLE.\n";
        return;
    }
    for (const auto &s : students) {
        s.display();
    }
}

void StudentManagement::saveStudents() const {
    ofstream file(filename);
    if (!file) {
        cerr << "ERROR IN SAVING STUDENT....!!!\n";
        return;
    }
    for (const auto &s : students) {
        s.saveToFile(file);
    }
}

void StudentManagement::loadStudents() {
    ifstream file(filename);
    if (!file) {
        return; // File doesn't exist yet
    }
    
    students.clear();
    while (file.peek() != EOF) {
        Student s = Student::loadFromFile(file);
        if (s.getId() != 0) {
            students.push_back(s);
            studentID = max(studentID, s.getId() + 1);
        }
    }
}

void StudentManagement::menu() {
    int choice;
    do {
        cout << "\n--------------------------Student Management System-------------------------------\n";
        cout << "1. ADD STUDENT      (CHOICE OPTION NO: 1)                   |\n";
        cout << "2. VIEW STUDENT     (CHOICE OPTION NO: 2)                   |\n";
        cout << "3. Exit             (CHOICE OPTION NO: 3)                   |\n";
        cout << "Enter CHOICE OPTION    --->>>|: ";
        
        while (!(cin >> choice) || choice < 1 || choice > 3) {
            cout << "INVALID CHOICE. Please ENTER 1-3: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        
        switch (choice) {
            case 1: 
                addStudent(); 
                break;
            case 2: 
                viewStudents(); 
                break;
            case 3: 
                cout << "RETURNING TO MAIN-MENU.....!!!\n"; 
                break;
        }
    } while (choice != 3);
}

int main() {
    UserAuth auth;
    StudentManagement sm;
    int choice;
    bool loggedIn = false;

    while (true) {
        cout << "\n\t\t\t------------------------------WELCOME TO FACULTY LOGIN SYSTEM(ERP) -----------------------------------\n";
        cout << "\t_____________________________________________MAIN MENU ______________________________________________\n";
        cout << "1. LOGIN:            (CHOICE OPTION NO: 1)                           |\n";
        cout << "2. REGISTER:         (CHOICE OPTION NO: 2)                           |\n";
        cout << "3. FORGOT PASSWORD:  (CHOICE OPTION NO: 3)                           |\n";
        cout << "4. EXIT:             (CHOICE OPTION NO: 4)                           |\n";
        cout << "Enter your CHOICE (OPTION):     ----->>>|    ";
        
        while (!(cin >> choice) || choice < 1 || choice > 4) {
            cout << "INVALID CHOICE. Please ENTER 1-4: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1:
                loggedIn = auth.login();
                if (loggedIn) {
                    sm.menu();
                }
                break;
            case 2:
                auth.registration();
                break;
            case 3:
                auth.forgotPassword();
                break;
            case 4:
                cout << "\n Thank You!!!See You ...\n";
                return 0;
        }
    }
}