#include <stdio.h>
#include <string.h>

#define MAX_EMPLOYEES 100

void clearInput(void);
void readLine(char *buffer, int size);

// Employee Structure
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

// Global Employee Array
struct Employee employees[MAX_EMPLOYEES];
int employeeCount = 0;

// Find Employee By ID
int findEmployee(int id)
{
    int i;

    for (i = 0; i < employeeCount; i++)
    {
        if (employees[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

// Load Employee Records
void loadEmployees()
{
    employeeCount = 5;

    // Employee 1
    employees[0].id = 1;
    strcpy(employees[0].name, "Adtiya Hindurao");
    employees[0].dept_id = 1;
    strcpy(employees[0].address, "Badlapur, Thane");
    strcpy(employees[0].post, "Professor");
    employees[0].age = 45;
    employees[0].salary = 85000;
    strcpy(employees[0].phone, "9820011111");

    // Employee 2
    employees[1].id = 2;
    strcpy(employees[1].name, "Pratik Kaduskar");
    employees[1].dept_id = 2;
    strcpy(employees[1].address, "Ghansoli, Navi Mumbai");
    strcpy(employees[1].post, "Associate Professor");
    employees[1].age = 40;
    employees[1].salary = 72000;
    strcpy(employees[1].phone, "9820022222");

    // Employee 3
    employees[2].id = 3;
    strcpy(employees[2].name, "Yuvraj Beloshe");
    employees[2].dept_id = 1;
    strcpy(employees[2].address, "Koparkhairane");
    strcpy(employees[2].post, "Assistant Professor");
    employees[2].age = 35;
    employees[2].salary = 60000;
    strcpy(employees[2].phone, "9820033333");

    // Employee 4
    employees[3].id = 4;
    strcpy(employees[3].name, "Mehul Kadam");
    employees[3].dept_id = 3;
    strcpy(employees[3].address, "Vashi");
    strcpy(employees[3].post, "Lecturer");
    employees[3].age = 32;
    employees[3].salary = 50000;
    strcpy(employees[3].phone, "9820044444");

    // Employee 5
    employees[4].id = 5;
    strcpy(employees[4].name, "Vikram Joshi");
    employees[4].dept_id = 4;
    strcpy(employees[4].address, "Dadar, Mumbai");
    strcpy(employees[4].post, "Librarian");
    employees[4].age = 38;
    employees[4].salary = 35000;
    strcpy(employees[4].phone, "9820055555");

    // MYSQL LATER
}

// Employee Menu
void employeeMenu()
{
    int choice, id, pos, i, field;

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
            // ADD EMPLOYEE
            case 1:

                if (employeeCount >= MAX_EMPLOYEES)
                {
                    printf("Employee list is full!\n");
                    break;
                }

                printf("Enter Employee ID: ");
                scanf("%d", &id);
                clearInput();

                if (findEmployee(id) != -1)
                {
                    printf("Employee ID already exists!\n");
                    break;
                }

                employees[employeeCount].id = id;

                printf("Enter Name: ");
                readLine(employees[employeeCount].name, 50);

                printf("Enter Department ID: ");
                scanf("%d", &employees[employeeCount].dept_id);
                clearInput();

                printf("Enter Address: ");
                readLine(employees[employeeCount].address, 100);

                printf("Enter Post: ");
                readLine(employees[employeeCount].post, 30);

                printf("Enter Age: ");
                scanf("%d", &employees[employeeCount].age);
                clearInput();

                printf("Enter Salary: ");
                scanf("%d", &employees[employeeCount].salary);
                clearInput();

                printf("Enter Phone Number: ");
                readLine(employees[employeeCount].phone, 11);

                employeeCount++;

                printf("\nEmployee added successfully!\n");
                break;

            // VIEW ALL EMPLOYEES
            case 2:

                if (employeeCount == 0)
                {
                    printf("No employees found!\n");
                    break;
                }

                printf("\n========== EMPLOYEE RECORDS ==========\n");

                printf("%-5s %-20s %-8s %-25s %-22s %-5s %-10s %-12s\n",
                       "ID", "Name", "Dept", "Address",
                       "Post", "Age", "Salary", "Phone");

                for (i = 0; i < employeeCount; i++)
                {
                    printf("%-5d %-20s %-8d %-25s %-22s %-5d %-10d %-12s\n",
                           employees[i].id,
                           employees[i].name,
                           employees[i].dept_id,
                           employees[i].address,
                           employees[i].post,
                           employees[i].age,
                           employees[i].salary,
                           employees[i].phone);
                }

                break;

            // SEARCH EMPLOYEE
            case 3:

                printf("Enter Employee ID: ");
                scanf("%d", &id);
                clearInput();

                pos = findEmployee(id);

                if (pos == -1)
                {
                    printf("Employee not found!\n");
                }
                else
                {
                    printf("\nEmployee Details:\n");
                    printf("ID: %d\n", employees[pos].id);
                    printf("Name: %s\n", employees[pos].name);
                    printf("Department ID: %d\n", employees[pos].dept_id);
                    printf("Address: %s\n", employees[pos].address);
                    printf("Post: %s\n", employees[pos].post);
                    printf("Age: %d\n", employees[pos].age);
                    printf("Salary: %d\n", employees[pos].salary);
                    printf("Phone: %s\n", employees[pos].phone);
                }

                break;

            // UPDATE EMPLOYEE
            case 4:

                printf("Enter Employee ID to update: ");
                scanf("%d", &id);
                clearInput();

                pos = findEmployee(id);

                if (pos == -1)
                {
                    printf("Employee not found!\n");
                    break;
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
                            readLine(employees[pos].name, 50);
                            break;

                        case 2:
                            printf("Enter New Department ID: ");
                            scanf("%d", &employees[pos].dept_id);
                            clearInput();
                            break;

                        case 3:
                            printf("Enter New Address: ");
                            readLine(employees[pos].address, 100);
                            break;

                        case 4:
                            printf("Enter New Post: ");
                            readLine(employees[pos].post, 30);
                            break;

                        case 5:
                            printf("Enter New Age: ");
                            scanf("%d", &employees[pos].age);
                            clearInput();
                            break;

                        case 6:
                            printf("Enter New Salary: ");
                            scanf("%d", &employees[pos].salary);
                            clearInput();
                            break;

                        case 7:
                            printf("Enter New Phone: ");
                            readLine(employees[pos].phone, 11);
                            break;

                        case 0:
                            printf("Update completed!\n");
                            break;

                        default:
                            printf("Invalid choice!\n");
                    }

                } while (field != 0);

                printf("\nUpdated Employee Details:\n");
                printf("ID: %d\n", employees[pos].id);
                printf("Name: %s\n", employees[pos].name);
                printf("Department ID: %d\n", employees[pos].dept_id);
                printf("Address: %s\n", employees[pos].address);
                printf("Post: %s\n", employees[pos].post);
                printf("Age: %d\n", employees[pos].age);
                printf("Salary: %d\n", employees[pos].salary);
                printf("Phone: %s\n", employees[pos].phone);

                break;

            // DELETE EMPLOYEE
            case 5:

                do
                {
                    printf("\nEnter Employee ID to delete (0 to stop): ");
                    scanf("%d", &id);
                    clearInput();

                    if (id == 0)
                    {
                        break;
                    }

                    pos = findEmployee(id);

                    if (pos == -1)
                    {
                        printf("Employee not found!\n");
                    }
                    else
                    {
                        for (i = pos; i < employeeCount - 1; i++)
                        {
                            employees[i] = employees[i + 1];
                        }

                        employeeCount--;

                        printf("Employee deleted successfully!\n");
                    }

                } while (id != 0);

                break;

            case 0:
                printf("Returning to Administration Menu...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

        void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int main(void) {
    employeeMenu();
    return 0;
}

    } while (choice != 0);
} 
int main(void) {
    employeeMenu();
    return 0;
}

void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void readLine(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}