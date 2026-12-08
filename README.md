# Smart-College-Management
Implemented student Management System with ERP authentication using C++, OOP and file handling, featuring user registration, login and password recovery.

# Smart EduLog++

A console-based **Student Management System with ERP-style authentication**, written in C++ for the TECHNEON-2K25 OOP project.

Users can register, log in and recover their username/password. After a successful login they can add and view student and teacher records (ID, name, age, attendance %, specialization).

## Features

- **Authentication**
  - Register a new user (credentials saved to `records.txt`)
  - Login with username and password
  - Forgot password: look up an account by username
- **Student management**
  - Add a student (auto-generated ID, name, age, attendance %)
  - View all students
- **Teacher management**
  - Add a teacher (auto-generated ID, name, specialization)
  - View all teachers
- **File handling** for persistent user credentials
- **Object-oriented design** with `Student`, `Teacher` and `studentManagement` classes

## Tech Stack

| Item | Details |
|------|---------|
| Language | C++ |
| Concepts | Classes and objects, constructors, `vector`, file handling (`fstream`), `switch` menus |
| IDE | Visual Studio Code |
| Compiler | g++ |

## Program Structure

```
main()
 ├── login()          -> checks records.txt
 ├── registration()   -> appends to records.txt
 ├── forgot()         -> searches records.txt by username
 └── studentManagement
      ├── Student   (id, name, age, attendance)
      └── Teacher   (id, name, specialization)
```

## Getting Started

### Prerequisites
- A C++ compiler (g++ / MinGW)
- Windows is recommended, since the code uses `system("cls")`

### Build and run

```bash
git clone https://github.com/<your-username>/<repo-name>.git
cd <repo-name>
g++ erp.cpp -o erp
./erp        # on Windows: .\erp
```

## Usage

```
-------------------- WELCOME --------------------
          _MAIN MENU_
1. Login
2. Register
3. Forgot Password
4. Exit
Enter your choice:
```

After login, the management menu appears:

```
----- Student Management System -----
1. Add Student
2. View Students
3. Add Teacher
4. View Teachers
5. Exit
```

### Sample run

```
Enter your choice: 2
Enter a New Username: aditya
Enter a New Password: aditya12
REGISTRATION SUCCESSFUL! You can now log in.
```

## Application Areas

Schools, colleges and universities for student registration, attendance tracking and record management, with secure access to student data through authentication.

## Known Limitations / Future Improvements

- Passwords are stored in plain text; hashing (e.g. SHA-256) should be added.
- Student and teacher records are held in memory only and are lost when the program exits. Saving them to `students.txt` is planned.
- Recursive calls to `main()` should be replaced with a loop.
- Input validation for age and attendance should be added.
- `system("cls")` is Windows-only; use a portable alternative.

## Team

**Group Members (Division B)**
- Anujay Aherkar
- Aditya Tikone
- Ibaad Fadnis
- Vedant Padile
- Pratik Patil


