
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

MYSQL *conn = NULL;

void clearInput()
{
    int c = getchar();

    while (c != '\n' && c != EOF)
        c = getchar();
}

void readLine(char str[], int size)
{
    if (fgets(str, size, stdin) == NULL)
    {
        str[0] = '\0';
        return;
    }

    int i = 0;

    while (str[i] != '\0' && str[i] != '\n')
        i++;

    if (str[i] == '\n')
        str[i] = '\0';
    else
        clearInput();
}

int connectDB()
{
    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!\n");
        return 0;
    }

    if (mysql_real_connect(conn, "localhost", "collegeuser", "college123", "college", 3306, NULL, 0) == NULL)
    {
        printf("Connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        conn = NULL;
        return 0;
    }

    printf("Connected to MySQL successfully!\n");
    return 1;
}

#include "employee.c"
#include "course.c"
#include "student.c"

int main()
{
    int choice;

    if (!connectDB())
    {
        return 1;
    }

    loadEmployees();
    loadCourses();
    loadStudents();

    do
    {
        printf("\n===== ADMINISTRATION =====\n");
        printf("1. Employee services\n");
        printf("2. Course services\n");
        printf("3. Student services\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        clearInput();

        switch (choice)
        {
            case 1:
                employeeMenu();
                break;

            case 2:
                courseMenu();
                break;

            case 3:
                studentMenu();
                break;

            case 0:
                printf("Bye\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 0);

    mysql_close(conn);

    return 0;
}
