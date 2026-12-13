int findCourse(int id) {
    char query[100];

    snprintf(query, sizeof(query),
             "SELECT id FROM course WHERE id = %d", id);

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


void loadCourses() {
    courseCount = 0;
}

void printCourse(MYSQL_ROW row) {
    printf("\nID         : %s\n", row[0]);
    printf("Name       : %s\n", row[1]);
    printf("Duration   : %s months\n", row[2]);
    printf("Fees       : %s\n", row[3]);
    printf("Teacher ID : %s\n", row[4]);
}

void addCourse() {
    int id, duration, fees, teacher;
    char name[50], escapedName[101];
    char query[300];

    printf("Course ID: ");
    scanf("%d", &id);
    clearInput();

    if (findCourse(id) != -1) {
        printf("A course with ID %d already exists.\n", id);
        return;
    }

    printf("Course name: ");
    readLine(name, sizeof(name));

    printf("Duration (months): ");
    scanf("%d", &duration);
    clearInput();

    printf("Fees: ");
    scanf("%d", &fees);
    clearInput();

    printf("Teacher ID: ");
    scanf("%d", &teacher);
    clearInput();

    if (findEmployee(teacher) == -1) {
        printf("Teacher with ID %d not found.\n", teacher);
        return;
    }

    mysql_real_escape_string(conn, escapedName, name, strlen(name));

    snprintf(query, sizeof(query),"INSERT INTO course (id, name, duration_months, fees, teacher_id) " "VALUES (%d, '%s', %d, %d, %d)",id, escapedName, duration, fees, teacher);

    if (mysql_query(conn, query) == 0) {
        printf("Course added successfully.\n");
    } else {
        printf("Error adding course: %s\n", mysql_error(conn));
    }
}

void printAllCourses() {
    if (mysql_query(conn, "SELECT * FROM course") != 0) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    MYSQL_RES *res = mysql_store_result(conn);

    if (res == NULL) {
        printf("Error: %s\n", mysql_error(conn));
        return;
    }

    if (mysql_num_rows(res) == 0) {
        printf("No courses added yet.\n");
        mysql_free_result(res);
        return;
    }

    printf("\n========== COURSE RECORDS ==========\n");
    printf("%-8s %-20s %-15s %-12s %-12s\n",
           "ID", "Name", "Duration", "Fees", "Teacher ID");

    MYSQL_ROW row;

    while ((row = mysql_fetch_row(res))) {
        printf("%-8s %-20.20s %-15s %-12s %-12s\n",
               row[0], row[1], row[2], row[3], row[4]);
    }

    mysql_free_result(res);
}

void searchCourse() {
    int id;
    char query[100];

    printf("Enter course ID to search: ");
    scanf("%d", &id);
    clearInput();

    snprintf(query, sizeof(query),
             "SELECT * FROM course WHERE id = %d", id);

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
        printf("Course with ID %d not found.\n", id);
    } else {
        printCourse(row);
    }

    mysql_free_result(res);
}

void updateCourse() {
    int id, choice, value;
    char name[50], escapedName[101];
    char query[300];

    printf("Enter course ID to update: ");
    scanf("%d", &id);
    clearInput();

    if (findCourse(id) == -1) {
        printf("Course with ID %d not found.\n", id);
        return;
    }

    do {
        printf("\nUpdate course ID %d:\n", id);
        printf("1. Name\n2. Duration (months)\n");
        printf("3. Fees\n4. Teacher ID\n0. Done\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1:
                printf("Course name: ");
                readLine(name, sizeof(name));

                mysql_real_escape_string(
                    conn, escapedName, name, strlen(name));

                snprintf(query, sizeof(query),
                         "UPDATE course SET name = '%s' WHERE id = %d",
                         escapedName, id);
                break;

            case 2:
                printf("Duration (months): ");
                scanf("%d", &value);
                clearInput();

                snprintf(query, sizeof(query),
                         "UPDATE course SET duration_months = %d WHERE id = %d",
                         value, id);
                break;

            case 3:
                printf("Fees: ");
                scanf("%d", &value);
                clearInput();

                snprintf(query, sizeof(query),
                         "UPDATE course SET fees = %d WHERE id = %d",
                         value, id);
                break;

            case 4:
                printf("Teacher ID: ");
                scanf("%d", &value);
                clearInput();

                if (findEmployee(value) == -1) {
                    printf("Teacher with ID %d not found.\n", value);
                    continue;
                }

                snprintf(query, sizeof(query),
                         "UPDATE course SET teacher_id = %d WHERE id = %d",
                         value, id);
                break;

            case 0:
                printf("Update finished.\n");
                continue;

            default:
                printf("Invalid choice. Please try again.\n");
                continue;
        }

        if (mysql_query(conn, query) == 0) {
            printf("Course updated successfully.\n");
        } else {
            printf("Error updating course: %s\n", mysql_error(conn));
        }

    } while (choice != 0);

    printf("\nUpdated course:\n");

    snprintf(query, sizeof(query),"SELECT * FROM course WHERE id = %d", id);

    if (mysql_query(conn, query) == 0) {
        MYSQL_RES *res = mysql_store_result(conn);

        if (res != NULL) {
            MYSQL_ROW row = mysql_fetch_row(res);

            if (row != NULL) {
                printCourse(row);
            }

            mysql_free_result(res);
        }
    }
}

void deleteCourse()
{
    int id;

    while (1)
    {
        printf("\nEnter Course ID to delete (0 to exit): ");
        scanf("%d", &id);
        clearInput();

        if (id == 0)
            break;

        if (findCourse(id) == -1)
        {
            printf("Course not found!\n");
            continue;
        }

        char query[200];
        sprintf(query, "DELETE FROM course WHERE id = %d", id);

        if (mysql_query(conn, query) == 0)
            printf("Course deleted successfully!\n");
        else
            printf("Error deleting course: %s\n", mysql_error(conn));
    }
}

void courseMenu() {
    int choice;

    do {
        printf("\n====== Course Services ======\n");
        printf("1. Add\n");
        printf("2. View all\n");
        printf("3. Search by ID\n");
        printf("4. Update\n");
        printf("5. Delete\n");
        printf("0. Back\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1: addCourse();       break;
            case 2: printAllCourses(); break;
            case 3: searchCourse();    break;
            case 4: updateCourse();    break;
            case 5: deleteCourse();    break;
            case 0: printf("Back to Administration menu...\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
}
