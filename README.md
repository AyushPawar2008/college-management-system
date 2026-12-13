# College Management System

## TEAM MEMBERS

- **Ayush Pawar** – [AyushPawar2008](https://github.com/AyushPawar2008)
- **Aditya Hindurao** – [AdityaHindurao](https://github.com/AdityaHindurao)
- **Aayush Dhumal** – [aayushdhumal150-hash](https://github.com/aayushdhumal150-hash)
- **Pratik Kaduskar** – [PratikKaduskar-23](https://github.com/PratikKaduskar-23)
- **Yuvraj Beloshe** – [yuvrajbeloshe19-hue](https://github.com/yuvrajbeloshe19-hue)
- **Varun Thakur** – [varunthakur2203-eng](https://github.com/varunthakur2203-eng)

## PROJECT OVERVIEW

The College Management System is a menu-driven, console-based application developed using C programming and connected to a MySQL database.

The system helps manage important college records through three main modules: Employee Management, Course Management and Student Management.

It allows users to add, view, search, update and delete records. MySQL is used to store information permanently, while C handles the application logic and user interaction.

## FEATURES

### 1. Employee Management
- Add new employee records.
- View all employee records.
- Search employees by ID.
- Update employee details.
- Delete employee records.

### 2. Course Management
- Add new course records.
- View all course records.
- Search courses by ID.
- Update course details.
- Delete course records.
- Assign teachers to courses using Employee IDs.

### 3. Student Management
- Add new student records.
- View all student records.
- Search students by ID.
- Update student details.
- Delete student records.
- Enrol students in courses using Course IDs.

## TECHNOLOGIES USED

- **Programming Language:** C
- **Database:** MySQL
- **MySQL Connector:** MySQL Connector/C
- **Code Editor:** Visual Studio Code
- **Version Control:** Git and GitHub

## DATABASE STRUCTURE

The project uses a MySQL database named `college` containing three main tables.

### 1. Employee Table
Stores employee information:
- Employee ID
- Name
- Department ID
- Address
- Post
- Age
- Salary
- Phone Number

### 2. Course Table
Stores course information:
- Course ID
- Course Name
- Duration in Months
- Fees
- Teacher ID

### 3. Student Table
Stores student information:
- Student ID
- Name
- Phone Number
- Year
- Course ID

### TABLE RELATIONSHIPS
- The `teacher_id` in the Course table references the `id` in the Employee table.
- The `course_id` in the Student table references the `id` in the Course table.

These relationships help maintain data consistency using foreign keys.

## PROJECT REQUIREMENTS

Before running the project, make sure you have:

- Windows operating system.
- GCC compiler (MinGW).
- MySQL Server installed and running.
- MySQL Connector/C installed.
- Visual Studio Code (recommended).

## DATABASE SETUP

1. Install and start MySQL Server.
2. Open MySQL Workbench and connect to your MySQL server.
3. Open the `college.sql` file from the project folder.
4. Execute the SQL script using the lightning bolt button.
5. Refresh the SCHEMAS panel.
6. Check that the `college` database has been created with the following tables:
   - employee
   - course
   - student

Make sure the MySQL connection details in the C source code match your local MySQL configuration.

## HOW TO COMPILE AND RUN

### Step 1: Open the Project

Open the College Management System project folder in Visual Studio Code.

### Step 2: Compile the Program

Open the VS Code terminal and execute:

```powershell
gcc main.c -o college.exe -I"C:\Program Files\MySQL\MySQL Server 26.10\include" -L"C:\Program Files\MySQL\MySQL Server 26.10\lib" -l:libmysql.lib
```

Note: The MySQL Connector/C include and library paths may differ depending on the installation location.

Only `main.c` needs to be compiled because the service files are included inside it.

### Step 3: Run the Program

Execute:

```powershell
.\college.exe
```

The application will connect to MySQL and display the Administration Menu.

Make sure the required MySQL DLL is available when running the application.

## SCREENSHOTS

### 1. Main Administration Menu
![Main Administration Menu](screenshots/Administrative-Menu.jpeg)

### 2. Employee Management Menu
![Employee Management Menu](screenshots/employee-Menu.jpeg)
![Employee View 1](screenshots/Employee-View.jpeg)
![Employee View 2](screenshots/Employee-view2.jpeg)
![Employee Update](screenshots/Employee-update.jpeg)

### 3. Course Management Menu
![Course Management Menu](screenshots/Course-Menu2.jpeg)
![Course Add and Search](screenshots/Course-Add-Search.jpeg)

### 4. Student Management Menu
![Student Management Menu](screenshots/Student-Menu.jpeg)
![Student Add](screenshots/Student-add.jpeg)

### 5. MySQL Workbench Database
![MySQL Workbench Database 1](screenshots/MySQL-Workbench-1.jpeg)
![MySQL Workbench Database 2](screenshots/MySQL-Workbench-2.jpeg)
![MySQL Workbench Database 3](screenshots/MySQL-Workbench-3.jpeg)

## CONCLUSION

The College Management System demonstrates how C programming can be integrated with a relational MySQL database to manage college information efficiently.

The project provides an organized way to maintain employee, course and student records through basic database operations. It also gives the team practical experience in C programming, database connectivity, Git, GitHub and collaborative software development.
