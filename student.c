int findStudent(int id)
{
    char query[100];

    snprintf(query, sizeof(query),
             "SELECT id FROM student WHERE id = %d", id);

    if (mysql_query(conn, query) != 0) {
        printf("Database error: %s\n", mysql_error(conn));
        return -1;
    }

    MYSQL_RES *res = mysql_store_result(conn);

    if (res == NULL) {
        printf("Database error: %s\n", mysql_error(conn));
        return -1;
    }

    int found = (mysql_num_rows(res) > 0);
    mysql_free_result(res);

    return found ? 0 : -1;
}

void displayStudent(MYSQL_ROW row)
{
    printf("\nStudent ID : %s", row[0]);
    printf("\nName       : %s", row[1]);
    printf("\nPhone      : %s", row[2]);
    printf("\nYear       : %s", row[3]);
    printf("\nCourse ID  : %s\n", row[4]);
}

void addStudent()
{
    int id, year, course_id;
    int i;
    char name[50], phone[11];
    char escapedName[101], escapedPhone[21];
    char query[300];

    printf("\nEnter Student ID: ");
    scanf("%d", &id);
    clearInput();

    if (findStudent(id) != -1) {
        printf("\nStudent ID already exists!\n");
        return;
    }

    printf("Enter Student Name: ");
    readLine(name, sizeof(name));

    printf("Enter Phone Number: ");
    readLine(phone, sizeof(phone));

    if (strlen(phone) != 10) {
        printf("\nPhone number must contain 10 digits!\n");
        return;
    }

    for (i = 0; i < 10; i++) {
        if (phone[i] < '0' || phone[i] > '9') {
            printf("\nInvalid phone number!\n");
            return;
        }
    }

    printf("Enter Year (1, 2, 3 or 4): ");
    scanf("%d", &year);
    clearInput();

    if (year < 1 || year > 4) {
        printf("\nInvalid year!\n");
        return;
    }

    printf("Enter Course ID: ");
    scanf("%d", &course_id);
    clearInput();

    if (findCourse(course_id) == -1) {
        printf("\nCourse not found! Student cannot be added.\n");
        return;
    }

    mysql_real_escape_string(conn, escapedName, name, strlen(name));
    mysql_real_escape_string(conn, escapedPhone, phone, strlen(phone));

    snprintf(query, sizeof(query),
        "INSERT INTO student (id, name, phone, year, course_id) "
        "VALUES (%d, '%s', '%s', %d, %d)",
        id, escapedName, escapedPhone, year, course_id);

    if (mysql_query(conn, query) == 0) {
        printf("\nStudent added successfully!\n");
    } else {
        printf("\nError adding student: %s\n", mysql_error(conn));
    }
}

void viewStudents()
{
    if (mysql_query(conn, "SELECT * FROM student") != 0) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);

    if (res == NULL) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    if (mysql_num_rows(res) == 0) {
        printf("\nNo students available!\n");
        mysql_free_result(res);
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");

    printf("%-8s %-20s %-12s %-8s %-10s\n",
           "ID", "Name", "Phone", "Year", "Course ID");

    MYSQL_ROW row;

    while ((row = mysql_fetch_row(res))) {
        printf("%-8s %-20.20s %-12s %-8s %-10s\n",
               row[0], row[1], row[2], row[3], row[4]);
    }

    mysql_free_result(res);
}

void searchStudent()
{
    int id;
    char query[100];

    printf("\nEnter Student ID to search: ");
    scanf("%d", &id);
    clearInput();

    snprintf(query, sizeof(query),
             "SELECT * FROM student WHERE id = %d", id);

    if (mysql_query(conn, query) != 0) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);

    if (res == NULL) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_ROW row = mysql_fetch_row(res);

    if (row == NULL) {
        printf("\nStudent not found!\n");
    } else {
        printf("\nStudent Found!\n");
        displayStudent(row);
    }

    mysql_free_result(res);
}

void updateStudent()
{
    int id, choice, value, i, valid;
    char name[50], phone[11];
    char escapedName[101], escapedPhone[21];
    char query[300];

    printf("\nEnter Student ID to update: ");
    scanf("%d", &id);
    clearInput();

    if (findStudent(id) == -1) {
        printf("\nStudent not found!\n");
        return;
    }

    do {
        printf("\n===== UPDATE STUDENT =====\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Year\n");
        printf("4. Course ID\n");
        printf("0. Done\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1:
                printf("Enter New Name: ");
                readLine(name, sizeof(name));

                mysql_real_escape_string(
                    conn, escapedName, name, strlen(name));

                snprintf(query, sizeof(query),
                         "UPDATE student SET name = '%s' WHERE id = %d",
                         escapedName, id);
                break;

            case 2:
                printf("Enter New Phone: ");
                readLine(phone, sizeof(phone));

                valid = (strlen(phone) == 10);

                for (i = 0; valid && i < 10; i++) {
                    if (phone[i] < '0' || phone[i] > '9') {
                        valid = 0;
                    }
                }

                if (!valid) {
                    printf("\nInvalid phone number! Keeping old number.\n");
                    continue;
                }

                mysql_real_escape_string(
                    conn, escapedPhone, phone, strlen(phone));

                snprintf(query, sizeof(query),
                         "UPDATE student SET phone = '%s' WHERE id = %d",
                         escapedPhone, id);
                break;

            case 3:
                printf("Enter New Year (1, 2, 3 or 4): ");
                scanf("%d", &value);
                clearInput();

                if (value < 1 || value > 4) {
                    printf("\nInvalid year! Year not changed.\n");
                    continue;
                }

                snprintf(query, sizeof(query),
                         "UPDATE student SET year = %d WHERE id = %d",
                         value, id);
                break;

            case 4:
                printf("Enter New Course ID: ");
                scanf("%d", &value);
                clearInput();

                if (findCourse(value) == -1) {
                    printf("\nCourse not found! Course ID not changed.\n");
                    continue;
                }

                snprintf(query, sizeof(query),
                         "UPDATE student SET course_id = %d WHERE id = %d",
                         value, id);
                break;

            case 0:
                printf("\nUpdate completed!\n");
                continue;

            default:
                printf("\nInvalid choice!\n");
                continue;
        }

        if (mysql_query(conn, query) == 0) {
            printf("\nStudent details updated!\n");
        } else {
            printf("\nError updating student: %s\n", mysql_error(conn));
        }

    } while (choice != 0);

    printf("\nUpdated Student Details:\n");

    snprintf(query, sizeof(query),
             "SELECT * FROM student WHERE id = %d", id);

    if (mysql_query(conn, query) == 0) {
        MYSQL_RES *res = mysql_store_result(conn);

        if (res != NULL) {
            MYSQL_ROW row = mysql_fetch_row(res);

            if (row != NULL) {
                displayStudent(row);
            }

            mysql_free_result(res);
        }
    }
}

void deleteStudent()
{
    int id;
    char query[100];

    do {
        printf("\nEnter Student ID to delete (0 to stop): ");
        scanf("%d", &id);
        clearInput();

        if (id == 0) {
            break;
        }

        if (findStudent(id) == -1) {
            printf("\nStudent not found!\n");
            continue;
        }

        snprintf(query, sizeof(query),
                 "DELETE FROM student WHERE id = %d", id);

        if (mysql_query(conn, query) == 0) {
            printf("\nStudent deleted successfully!\n");
        } else {
            printf("\nError deleting student: %s\n", mysql_error(conn));
        }

    } while (id != 0);
}

void studentMenu()
{
    int choice;

    do {
        printf("\n========== STUDENT SERVICE ==========\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student By ID\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("0. Back\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1: addStudent();    break;
            case 2: viewStudents();  break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 0:
                printf("\nReturning to Administration Menu...\n");
                break;
            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 0);
}
