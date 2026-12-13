#define MAX_COURSES 100

struct Course
{
    int id;
    char name[50];
    int duration_months;
    int fees;
    int teacher_id;
};

struct Course courses[MAX_COURSES];
int courseCount = 0;

int findCourse(int id)
{
    for (int i = 0; i < courseCount; i++)
    {
        if (courses[i].id == id)
            return i;
    }
    return -1;
}

void loadCourses()
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    courseCount = 0;

    if (mysql_query(conn, "SELECT id, name, duration_months, fees, teacher_id FROM course") != 0)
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

    while ((row = mysql_fetch_row(result)) != NULL && courseCount < MAX_COURSES)
    {
        courses[courseCount].id = atoi(row[0]);
        snprintf(courses[courseCount].name, sizeof(courses[courseCount].name), "%s", row[1] ? row[1] : "");
        courses[courseCount].duration_months = row[2] ? atoi(row[2]) : 0;
        courses[courseCount].fees = row[3] ? atoi(row[3]) : 0;
        courses[courseCount].teacher_id = row[4] ? atoi(row[4]) : 0;
        courseCount++;
    }

    mysql_free_result(result);
}

void printCourse(struct Course course)
{
    printf("\nCourse ID   : %d\n", course.id);
    printf("Name        : %s\n", course.name);
    printf("Duration    : %d months\n", course.duration_months);
    printf("Fees        : %d\n", course.fees);
    printf("Teacher ID  : %d\n", course.teacher_id);
}

int saveCourse(struct Course course)
{
    char name[101];
    char query[300];

    mysql_real_escape_string(conn, name, course.name, strlen(course.name));

    snprintf(query, sizeof(query),
             "UPDATE course SET name='%s', duration_months=%d, fees=%d, teacher_id=%d WHERE id=%d",
             name, course.duration_months, course.fees, course.teacher_id, course.id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return 0;
    }

    return 1;
}

void addCourse()
{
    struct Course course;
    char name[101];
    char query[300];

    if (courseCount >= MAX_COURSES)
    {
        printf("Course list is full!\n");
        return;
    }

    printf("Enter Course ID: ");
    scanf("%d", &course.id);
    clearInput();

    if (findCourse(course.id) != -1)
    {
        printf("Course ID already exists!\n");
        return;
    }

    printf("Enter Course Name: ");
    readLine(course.name, sizeof(course.name));

    printf("Enter Duration in Months: ");
    scanf("%d", &course.duration_months);
    clearInput();

    printf("Enter Fees: ");
    scanf("%d", &course.fees);
    clearInput();

    printf("Enter Teacher ID: ");
    scanf("%d", &course.teacher_id);
    clearInput();

    if (findEmployee(course.teacher_id) == -1)
    {
        printf("Teacher not found!\n");
        return;
    }

    mysql_real_escape_string(conn, name, course.name, strlen(course.name));

    snprintf(query, sizeof(query),
             "INSERT INTO course (id, name, duration_months, fees, teacher_id) VALUES (%d, '%s', %d, %d, %d)",
             course.id, name, course.duration_months, course.fees, course.teacher_id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    courses[courseCount] = course;
    courseCount++;

    printf("Course added successfully!\n");
}

void printAllCourses()
{
    if (courseCount == 0)
    {
        printf("No courses found!\n");
        return;
    }

    printf("\n========== COURSE RECORDS ==========\n");
    printf("%-8s %-20s %-15s %-12s %-12s\n",
           "ID", "Name", "Duration", "Fees", "Teacher ID");

    for (int i = 0; i < courseCount; i++)
    {
        printf("%-8d %-20.20s %-15d %-12d %-12d\n",
               courses[i].id,
               courses[i].name,
               courses[i].duration_months,
               courses[i].fees,
               courses[i].teacher_id);
    }
}

void searchCourse()
{
    int id, pos;

    printf("Enter Course ID to search: ");
    scanf("%d", &id);
    clearInput();

    pos = findCourse(id);

    if (pos == -1)
    {
        printf("Course not found!\n");
        return;
    }

    printCourse(courses[pos]);
}

void updateCourse()
{
    int id, pos, choice, valid;
    struct Course updated;

    printf("Enter Course ID to update: ");
    scanf("%d", &id);
    clearInput();

    pos = findCourse(id);

    if (pos == -1)
    {
        printf("Course not found!\n");
        return;
    }

    updated = courses[pos];

    do
    {
        printf("\n========== UPDATE COURSE ==========\n");
        printf("1. Name\n");
        printf("2. Duration\n");
        printf("3. Fees\n");
        printf("4. Teacher ID\n");
        printf("0. Done\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        clearInput();
        valid = 1;
        switch (choice)
        {
            case 1:
                printf("Enter New Course Name: ");
                readLine(updated.name, sizeof(updated.name));
                break;

            case 2:
                printf("Enter New Duration: ");
                scanf("%d", &updated.duration_months);
                clearInput();
                break;

            case 3:
                printf("Enter New Fees: ");
                scanf("%d", &updated.fees);
                clearInput();
                break;

            case 4:
                printf("Enter New Teacher ID: ");
                scanf("%d", &updated.teacher_id);
                clearInput();

                if (findEmployee(updated.teacher_id) == -1)
                {
                    printf("Teacher not found!\n");
                    updated = courses[pos];
                    valid = 0;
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
            if (saveCourse(updated))
            {
                courses[pos] = updated;
                printf("Course updated successfully!\n");
            }
            else
            {
                updated = courses[pos];
            }
        }

    } while (choice != 0);

    printCourse(courses[pos]);
}

void deleteCourse()
{
    int id, pos;
    char query[100];

    printf("Enter Course ID to delete (0 to stop): ");
    scanf("%d", &id);
    clearInput();

    if (id == 0)
        return;

    pos = findCourse(id);

    if (pos == -1)
    {
        printf("Course not found!\n");
        return;
    }

    snprintf(query, sizeof(query), "DELETE FROM course WHERE id=%d", id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    for (int i = pos; i < courseCount - 1; i++)
    {
        courses[i] = courses[i + 1];
    }

    courseCount--;

    printf("Course deleted successfully!\n");
}

void courseMenu()
{
    int choice;

    do
    {
        printf("\n========== COURSE MENU ==========\n");
        printf("1. Add Course\n");
        printf("2. View All Courses\n");
        printf("3. Search Course by ID\n");
        printf("4. Update Course\n");
        printf("5. Delete Course\n");
        printf("0. Back\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        clearInput();

        switch (choice)
        {
            case 1:
                addCourse();
                break;

            case 2:
                printAllCourses();
                break;

            case 3:
                searchCourse();
                break;

            case 4:
                updateCourse();
                break;

            case 5:
                deleteCourse();
                break;

            case 0:
                printf("Returning to Administration Menu...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 0);
}
