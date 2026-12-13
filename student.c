#define MAX_STUDENTS 100

struct Student
{
    int id;
    char name[50];
    char phone[11];
    int year;
    int course_id;
};

struct Student students[MAX_STUDENTS];
int studentCount = 0;

int findStudent(int id)
{
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].id == id)
            return i;
    }

    return -1;
}

int validStudentPhone(char phone[])
{
    if (strlen(phone) != 10)
        return 0;

    for (int i = 0; i < 10; i++)
    {
        if (phone[i] < '0' || phone[i] > '9')
            return 0;
    }

    return 1;
}

void loadStudents()
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    studentCount = 0;

    if (mysql_query(conn, "SELECT id, name, phone, year, course_id FROM student") != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL && studentCount < MAX_STUDENTS)
    {
        students[studentCount].id = atoi(row[0]);
        snprintf(students[studentCount].name, sizeof(students[studentCount].name), "%s", row[1] ? row[1] : "");
        snprintf(students[studentCount].phone, sizeof(students[studentCount].phone), "%s", row[2] ? row[2] : "");
        students[studentCount].year = row[3] ? atoi(row[3]) : 0;
        students[studentCount].course_id = row[4] ? atoi(row[4]) : 0;
        studentCount++;
    }

    mysql_free_result(result);
}

void displayStudent(struct Student student)
{
    printf("\nStudent ID : %d\n", student.id);
    printf("Name       : %s\n", student.name);
    printf("Phone      : %s\n", student.phone);
    printf("Year       : %d\n", student.year);
    printf("Course ID  : %d\n", student.course_id);
}

int saveStudent(struct Student student)
{
    char name[101];
    char query[300];

    mysql_real_escape_string(conn, name, student.name, strlen(student.name));

    snprintf(query, sizeof(query),
             "UPDATE student SET name='%s', phone='%s', year=%d, course_id=%d WHERE id=%d",
             name, student.phone, student.year, student.course_id, student.id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return 0;
    }

    return 1;
}

void addStudent()
{
    struct Student student;
    char name[101];
    char query[300];

    if (studentCount >= MAX_STUDENTS)
    {
        printf("Student list is full!\n");
        return;
    }

    printf("Enter Student ID: ");
    scanf("%d", &student.id);
    clearInput();

    if (findStudent(student.id) != -1)
    {
        printf("Student ID already exists!\n");
        return;
    }

    printf("Enter Student Name: ");
    readLine(student.name, sizeof(student.name));

    printf("Enter Phone Number: ");
    readLine(student.phone, sizeof(student.phone));

    if (!validStudentPhone(student.phone))
    {
        printf("Phone number must contain exactly 10 digits!\n");
        return;
    }

    printf("Enter Year (1, 2 , 3 or 4): ");
    scanf("%d", &student.year);
    clearInput();

    if (student.year < 1 || student.year > 4)
    {
        printf("Invalid year!\n");
        return;
    }

    printf("Enter Course ID: ");
    scanf("%d", &student.course_id);
    clearInput();

    if (findCourse(student.course_id) == -1)
    {
        printf("Course not found!\n");
        return;
    }

    mysql_real_escape_string(conn, name, student.name, strlen(student.name));

    snprintf(query, sizeof(query),
             "INSERT INTO student (id, name, phone, year, course_id) VALUES (%d, '%s', '%s', %d, %d)",
             student.id, name, student.phone, student.year, student.course_id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    students[studentCount] = student;
    studentCount++;

    printf("Student added successfully!\n");
}

void viewStudents()
{
    if (studentCount == 0)
    {
        printf("No students found!\n");
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");
    printf("%-8s %-20s %-12s %-8s %-10s\n",
           "ID", "Name", "Phone", "Year", "Course ID");

    for (int i = 0; i < studentCount; i++)
    {
        printf("%-8d %-20.20s %-12s %-8d %-10d\n",
               students[i].id,
               students[i].name,
               students[i].phone,
               students[i].year,
               students[i].course_id);
    }
}

void searchStudent()
{
    int id, pos;

    printf("Enter Student ID to search: ");
    scanf("%d", &id);
    clearInput();

    pos = findStudent(id);

    if (pos == -1)
    {
        printf("Student not found!\n");
        return;
    }

    displayStudent(students[pos]);
}

void updateStudent()
{
    int id, pos, choice, valid;
    struct Student updated;

    printf("Enter Student ID to update: ");
    scanf("%d", &id);
    clearInput();

    pos = findStudent(id);

    if (pos == -1)
    {
        printf("Student not found!\n");
        return;
    }

    updated = students[pos];

    do
    {
        printf("\n========== UPDATE STUDENT ==========\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Year\n");
        printf("4. Course ID\n");
        printf("0. Done\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        clearInput();
        valid = 1;
        switch (choice)
        {
            case 1:
                printf("Enter New Name: ");
                readLine(updated.name, sizeof(updated.name));
                break;

            case 2:
                printf("Enter New Phone: ");
                readLine(updated.phone, sizeof(updated.phone));

                if (!validStudentPhone(updated.phone))
                {
                    printf("Invalid phone number!\n");
                    valid = 0;
                    updated = students[pos];
                }
                break;

            case 3:
                printf("Enter New Year (1, 2, 3 or 4): ");
                scanf("%d", &updated.year);
                clearInput();

                if (updated.year < 1 || updated.year > 4)
                {
                    printf("Invalid year!\n");
                    valid =0;
                    updated = students[pos];
                }
                break;

            case 4:
                printf("Enter New Course ID: ");
                scanf("%d", &updated.course_id);
                clearInput();

                if (findCourse(updated.course_id) == -1)
                {
                    printf("Course not found!\n");
                    valid =0;
                    updated = students[pos];
                }
                break;

            case 0:
                break;

            default:
                printf("Invalid choice!\n");
                break;
        }

       if (choice >= 1 && choice <= 4 && valid)
{
    if (saveStudent(updated))
    {
        students[pos] = updated;
        printf("Student updated successfully!\n");
    }
    else
    {
        updated = students[pos];
    }
}
else if (choice >= 1 && choice <= 4)
{
    updated = students[pos];
}
    } while (choice != 0);

    displayStudent(students[pos]);
}

void deleteStudent()
{
    int id, pos;
    char query[100];

    printf("Enter Student ID to delete (0 to stop): ");
    scanf("%d", &id);
    clearInput();

    if (id == 0)
        return;

    pos = findStudent(id);

    if (pos == -1)
    {
        printf("Student not found!\n");
        return;
    }

    snprintf(query, sizeof(query), "DELETE FROM student WHERE id=%d", id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    for (int i = pos; i < studentCount - 1; i++)
    {
        students[i] = students[i + 1];
    }

    studentCount--;

    printf("Student deleted successfully!\n");
}

void studentMenu()
{
    int choice;

    do
    {
        printf("\n========== STUDENT MENU ==========\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("0. Back\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        clearInput();

        switch (choice)
        {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 0:
                printf("Returning to Administration Menu...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);
}
