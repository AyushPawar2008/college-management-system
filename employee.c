int findEmployee(int id)
{
    char query[100];
    MYSQL_RES *result;
    MYSQL_ROW row;

    sprintf(query, "SELECT id FROM employee WHERE id = %d", id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return -1;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
        return -1;

    row = mysql_fetch_row(result);

    if (row != NULL)
    {
        mysql_free_result(result);
        return 0;   
    }

    mysql_free_result(result);
    return -1;      
}

void printEmployee(MYSQL_ROW row)
{
    printf("\n========== EMPLOYEE DETAILS ==========\n");
    printf("ID            : %s\n", row[0]);
    printf("Name          : %s\n", row[1]);
    printf("Department ID : %s\n", row[2] ? row[2] : "");
    printf("Address       : %s\n", row[3] ? row[3] : "");
    printf("Post          : %s\n", row[4] ? row[4] : "");
    printf("Age           : %s\n", row[5] ? row[5] : "");
    printf("Salary        : %s\n", row[6] ? row[6] : "");
    printf("Phone         : %s\n", row[7] ? row[7] : "");
}

void addEmployee()
{
    int id, dept_id, age, salary;

    char name[50];
    char address[100];
    char post[30];
    char phone[11];

    char escName[101];
    char escAddress[201];
    char escPost[61];
    char escPhone[21];

    char query[1000];

    printf("Enter Employee ID: ");
    scanf("%d", &id);
    clearInput();

    if (findEmployee(id) != -1)
    {
        printf("Employee ID already exists!\n");
        return;
    }

    printf("Enter Name: ");
    readLine(name, sizeof(name));

    printf("Enter Department ID: ");
    scanf("%d", &dept_id);
    clearInput();

    printf("Enter Address: ");
    readLine(address, sizeof(address));

    printf("Enter Post: ");
    readLine(post, sizeof(post));

    printf("Enter Age: ");
    scanf("%d", &age);
    clearInput();

    printf("Enter Salary: ");
    scanf("%d", &salary);
    clearInput();

    printf("Enter Phone Number: ");
    readLine(phone, sizeof(phone));

    mysql_real_escape_string(conn, escName, name, strlen(name));
    mysql_real_escape_string(conn, escAddress, address, strlen(address));
    mysql_real_escape_string(conn, escPost, post, strlen(post));
    mysql_real_escape_string(conn, escPhone, phone, strlen(phone));

    snprintf(query, sizeof(query),
        "INSERT INTO employee "
        "(id, name, dept_id, address, post, age, salary, phone) "
        "VALUES (%d, '%s', %d, '%s', '%s', %d, %d, '%s')",
        id, escName, dept_id, escAddress, escPost,
        age, salary, escPhone);

    if (mysql_query(conn, query) == 0)
        printf("\nEmployee added successfully!\n");
    else
        printf("Error adding employee: %s\n", mysql_error(conn));
}

void viewEmployees()
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    if (mysql_query(conn, "SELECT * FROM employee") != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
        return;

    if (mysql_num_rows(result) == 0)
    {
        printf("\nNo employees found!\n");
        mysql_free_result(result);
        return;
    }

    printf("\n========== EMPLOYEE RECORDS ==========\n");

    printf("%-5s %-20s %-8s %-25s %-22s %-5s %-10s %-12s\n",
           "ID", "Name", "Dept", "Address",
           "Post", "Age", "Salary", "Phone");

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        printf("%-5s %-20.20s %-8s %-25.25s %-22.22s %-5s %-10s %-12s\n",
               row[0], row[1], row[2] ? row[2] : "",
               row[3] ? row[3] : "", row[4] ? row[4] : "",
               row[5] ? row[5] : "", row[6] ? row[6] : "",
               row[7] ? row[7] : "");
    }

    mysql_free_result(result);
}

void searchEmployee()
{
    int id;
    char query[100];

    MYSQL_RES *result;
    MYSQL_ROW row;

    printf("Enter Employee ID: ");
    scanf("%d", &id);
    clearInput();

    snprintf(query, sizeof(query),
             "SELECT * FROM employee WHERE id = %d", id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
        return;

    row = mysql_fetch_row(result);

    if (row == NULL)
        printf("Employee not found!\n");
    else
        printEmployee(row);

    mysql_free_result(result);
}

void updateEmployee()
{
    int id, field, value;
    char input[100];
    char escaped[201];
    char query[500];

    printf("Enter Employee ID to update: ");
    scanf("%d", &id);
    clearInput();

    if (findEmployee(id) == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    do
    {
        printf("\n========== UPDATE EMPLOYEE ==========\n");
        printf("1. Name\n");
        printf("2. Department ID\n");
        printf("3. Address\n");
        printf("4. Post\n");
        printf("5. Age\n");
        printf("6. Salary\n");
        printf("7. Phone\n");
        printf("0. Done\n");

        printf("Enter your choice: ");
        scanf("%d", &field);
        clearInput();

        switch (field)
        {
            case 1:
                printf("Enter New Name: ");
                readLine(input, sizeof(input));

                mysql_real_escape_string(conn, escaped,
                                          input, strlen(input));

                snprintf(query, sizeof(query),
                         "UPDATE employee SET name = '%s' WHERE id = %d",
                         escaped, id);
                break;

            case 2:
                printf("Enter New Department ID: ");
                scanf("%d", &value);
                clearInput();

                snprintf(query, sizeof(query),
                         "UPDATE employee SET dept_id = %d WHERE id = %d",
                         value, id);
                break;

            case 3:
                printf("Enter New Address: ");
                readLine(input, sizeof(input));

                mysql_real_escape_string(conn, escaped,
                                          input, strlen(input));

                snprintf(query, sizeof(query),
                         "UPDATE employee SET address = '%s' WHERE id = %d",
                         escaped, id);
                break;

            case 4:
                printf("Enter New Post: ");
                readLine(input, sizeof(input));

                mysql_real_escape_string(conn, escaped,
                                          input, strlen(input));

                snprintf(query, sizeof(query),
                         "UPDATE employee SET post = '%s' WHERE id = %d",
                         escaped, id);
                break;

            case 5:
                printf("Enter New Age: ");
                scanf("%d", &value);
                clearInput();

                snprintf(query, sizeof(query),
                         "UPDATE employee SET age = %d WHERE id = %d",
                         value, id);
                break;

            case 6:
                printf("Enter New Salary: ");
                scanf("%d", &value);
                clearInput();

                snprintf(query, sizeof(query),
                         "UPDATE employee SET salary = %d WHERE id = %d",
                         value, id);
                break;

            case 7:
                printf("Enter New Phone: ");
                readLine(input, sizeof(input));

                mysql_real_escape_string(conn, escaped,
                                          input, strlen(input));

                snprintf(query, sizeof(query),
                         "UPDATE employee SET phone = '%s' WHERE id = %d",
                         escaped, id);
                break;

            case 0:
                printf("Update completed!\n");
                continue;

            default:
                printf("Invalid choice!\n");
                continue;
        }

        if (mysql_query(conn, query) == 0)
            printf("Employee details updated successfully!\n");
        else
            printf("Update failed: %s\n", mysql_error(conn));

    } while (field != 0);

    searchEmployeeById: ;

    snprintf(query, sizeof(query),
             "SELECT * FROM employee WHERE id = %d", id);

    if (mysql_query(conn, query) == 0)
    {
        MYSQL_RES *result = mysql_store_result(conn);

        if (result != NULL)
        {
            MYSQL_ROW row = mysql_fetch_row(result);

            if (row != NULL)
                printEmployee(row);

            mysql_free_result(result);
        }
    }
}

void deleteEmployee()
{
    int id;
    char query[100];

    do
    {
        printf("\nEnter Employee ID to delete (0 to stop): ");
        scanf("%d", &id);
        clearInput();

        if (id == 0)
            break;

        if (findEmployee(id) == -1)
        {
            printf("Employee not found!\n");
            continue;
        }

        snprintf(query, sizeof(query),
                 "DELETE FROM employee WHERE id = %d", id);

        if (mysql_query(conn, query) == 0)
            printf("Employee deleted successfully!\n");
        else
            printf("Delete failed: %s\n", mysql_error(conn));

    } while (id != 0);
}

void employeeMenu()
{
    int choice;

    do
    {
        printf("\n========== EMPLOYEE MENU ==========\n");
        printf("1. Add Employee\n");
        printf("2. View All Employees\n");
        printf("3. Search Employee by ID\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("0. Back\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice)
        {
            case 1:
                addEmployee();
                break;

            case 2:
                viewEmployees();
                break;

            case 3:
                searchEmployee();
                break;

            case 4:
                updateEmployee();
                break;

            case 5:
                deleteEmployee();
                break;

            case 0:
                printf("Returning to Administration Menu...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 0);
} 