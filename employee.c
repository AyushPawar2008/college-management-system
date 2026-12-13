#define MAX_EMPLOYEES 100

struct Employee
{
    int id;
    char name[50];
    int dept_id;
    char address[100];
    char post[30];
    int age;
    int salary;
    char phone[11];
};

struct Employee employees[MAX_EMPLOYEES];
int employeeCount = 0;

int findEmployee(int id)
{
    for (int i = 0; i < employeeCount; i++)
    {
        if (employees[i].id == id)
            return i;
    }

    return -1;
}

int validEmployeePhone(char phone[])
{
    if (strlen(phone) != 10)
        return 0;

    for (int i = 0; phone[i] != '\0'; i++)
    {
        if (phone[i] < '0' || phone[i] > '9')
            return 0;
    }

    return 1;
}

void loadEmployees()
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    employeeCount = 0;

    if (mysql_query(conn, "SELECT id, name, dept_id, address, post, age, salary, phone FROM employee") != 0)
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

    while ((row = mysql_fetch_row(result)) != NULL && employeeCount < MAX_EMPLOYEES)
    {
        employees[employeeCount].id = atoi(row[0]);
        snprintf(employees[employeeCount].name, sizeof(employees[employeeCount].name), "%s", row[1] ? row[1] : "");
        employees[employeeCount].dept_id = row[2] ? atoi(row[2]) : 0;
        snprintf(employees[employeeCount].address, sizeof(employees[employeeCount].address), "%s", row[3] ? row[3] : "");
        snprintf(employees[employeeCount].post, sizeof(employees[employeeCount].post), "%s", row[4] ? row[4] : "");
        employees[employeeCount].age = row[5] ? atoi(row[5]) : 0;
        employees[employeeCount].salary = row[6] ? atoi(row[6]) : 0;
        snprintf(employees[employeeCount].phone, sizeof(employees[employeeCount].phone), "%s", row[7] ? row[7] : "");

        employeeCount++;
    }

    mysql_free_result(result);
}

void displayEmployee(struct Employee e)
{
    printf("\nEmployee Details\n");
    printf("ID: %d\n", e.id);
    printf("Name: %s\n", e.name);
    printf("Department ID: %d\n", e.dept_id);
    printf("Address: %s\n", e.address);
    printf("Post: %s\n", e.post);
    printf("Age: %d\n", e.age);
    printf("Salary: %d\n", e.salary);
    printf("Phone: %s\n", e.phone);
}

int saveEmployee(struct Employee e)
{
    char name[100], address[200], post[60], phone[22];
    char query[600];

    mysql_real_escape_string(conn, name, e.name, strlen(e.name));
    mysql_real_escape_string(conn, address, e.address, strlen(e.address));
    mysql_real_escape_string(conn, post, e.post, strlen(e.post));
    mysql_real_escape_string(conn, phone, e.phone, strlen(e.phone));

    snprintf(query, sizeof(query),
             "UPDATE employee SET name='%s', dept_id=%d, address='%s', post='%s', age=%d, salary=%d, phone='%s' WHERE id=%d",
             name, e.dept_id, address, post, e.age, e.salary, phone, e.id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return 0;
    }

    return 1;
}

void addEmployee()
{
    struct Employee e;
    char name[100], address[200], post[60], phone[22];
    char query[600];

    if (employeeCount >= MAX_EMPLOYEES)
    {
        printf("Employee list is full!\n");
        return;
    }

    printf("Enter Employee ID: ");
    scanf("%d", &e.id);
    clearInput();

    if (findEmployee(e.id) != -1)
    {
        printf("Employee ID already exists!\n");
        return;
    }

    printf("Enter Name: ");
    readLine(e.name, sizeof(e.name));

    printf("Enter Department ID: ");
    scanf("%d", &e.dept_id);
    clearInput();

    printf("Enter Address: ");
    readLine(e.address, sizeof(e.address));

    printf("Enter Post: ");
    readLine(e.post, sizeof(e.post));

    printf("Enter Age: ");
    scanf("%d", &e.age);
    clearInput();

    printf("Enter Salary: ");
    scanf("%d", &e.salary);
    clearInput();

    printf("Enter Phone Number: ");
    readLine(e.phone, sizeof(e.phone));

    if (!validEmployeePhone(e.phone))
    {
        printf("Phone number must contain exactly 10 digits!\n");
        return;
    }

    mysql_real_escape_string(conn, name, e.name, strlen(e.name));
    mysql_real_escape_string(conn, address, e.address, strlen(e.address));
    mysql_real_escape_string(conn, post, e.post, strlen(e.post));
    mysql_real_escape_string(conn, phone, e.phone, strlen(e.phone));

    snprintf(query, sizeof(query),
             "INSERT INTO employee (id, name, dept_id, address, post, age, salary, phone) VALUES (%d, '%s', %d, '%s', '%s', %d, %d, '%s')",
             e.id, name, e.dept_id, address, post, e.age, e.salary, phone);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    employees[employeeCount] = e;
    employeeCount++;

    printf("Employee added successfully!\n");
}

void viewEmployees()
{
    if (employeeCount == 0)
    {
        printf("No employees found!\n");
        return;
    }

    printf("\n========== EMPLOYEE RECORDS ==========\n");
    printf("%-5s %-20s %-8s %-25s %-22s %-5s %-10s %-12s\n",
           "ID", "Name", "Dept", "Address", "Post", "Age", "Salary", "Phone");

    for (int i = 0; i < employeeCount; i++)
    {
        printf("%-5d %-20.20s %-8d %-25.25s %-22.22s %-5d %-10d %-12s\n",
               employees[i].id,
               employees[i].name,
               employees[i].dept_id,
               employees[i].address,
               employees[i].post,
               employees[i].age,
               employees[i].salary,
               employees[i].phone);
    }
}

void searchEmployee()
{
    int id, pos;

    printf("Enter Employee ID: ");
    scanf("%d", &id);
    clearInput();

    pos = findEmployee(id);

    if (pos == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    displayEmployee(employees[pos]);
}

void updateEmployee()
{
    int id, pos, field, valid;
    struct Employee updated;

    printf("Enter Employee ID to update: ");
    scanf("%d", &id);
    clearInput();

    pos = findEmployee(id);

    if (pos == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    updated = employees[pos];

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
        valid = 1;
        switch (field)
        {
            case 1:
                printf("Enter New Name: ");
                readLine(updated.name, sizeof(updated.name));
                break;

            case 2:
                printf("Enter New Department ID: ");
                scanf("%d", &updated.dept_id);
                clearInput();
                break;

            case 3:
                printf("Enter New Address: ");
                readLine(updated.address, sizeof(updated.address));
                break;

            case 4:
                printf("Enter New Post: ");
                readLine(updated.post, sizeof(updated.post));
                break;

            case 5:
                printf("Enter New Age: ");
                scanf("%d", &updated.age);
                clearInput();
                break;

            case 6:
                printf("Enter New Salary: ");
                scanf("%d", &updated.salary);
                clearInput();
                break;

            case 7:
                printf("Enter New Phone: ");
                readLine(updated.phone, sizeof(updated.phone));

                if (!validEmployeePhone(updated.phone))
                {
                    printf("Phone number must contain exactly 10 digits!\n");
                    updated = employees[pos];
                    valid = 0;
                }
                break;

            case 0:
                break;

            default:
                printf("Invalid choice!\n");
        }

        if (field >= 1 && field <= 7 && valid)
        {
            if (saveEmployee(updated))
            {
                employees[pos] = updated;
                printf("Employee updated successfully!\n");
            }
            else
            {
                updated = employees[pos];
            }
        }

    } while (field != 0);

    displayEmployee(employees[pos]);
}

void deleteEmployee()
{
    int id, pos;
    char query[100];

    printf("Enter Employee ID to delete (0 to stop): ");
    scanf("%d", &id);
    clearInput();

    if (id == 0)
        return;

    pos = findEmployee(id);

    if (pos == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    snprintf(query, sizeof(query), "DELETE FROM employee WHERE id = %d", id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return;
    }

    for (int i = pos; i < employeeCount - 1; i++)
    {
        employees[i] = employees[i + 1];
    }

    employeeCount--;

    printf("Employee deleted successfully!\n");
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
                printf("Invalid choice!\n");
        }

    } while (choice != 0);
}  
