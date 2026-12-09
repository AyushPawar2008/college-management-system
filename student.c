#include <ctype.h>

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
    int i;

    for (i = 0; i < studentCount; i++)
    {
        if (students[i].id == id)
        {
            return i;
        }
    }

    return -1;
}

void displayStudent(int i)
{
    printf("\nStudent ID : %d", students[i].id);
    printf("\nName       : %s", students[i].name);
    printf("\nPhone      : %s", students[i].phone);
    printf("\nYear       : %d", students[i].year);
    printf("\nCourse ID  : %d\n", students[i].course_id);
}

void loadStudents()
{
    studentCount = 0;

}

void addStudent()
{
    struct Student s;

    if (studentCount >= MAX_STUDENTS)
    {
        printf("\nStudent list is full!\n");
        return;
    }

    printf("\nEnter Student ID: ");
    scanf("%d", &s.id);
    clearInput();

    if (findStudent(s.id) != -1)
    {
        printf("\nStudent ID already exists!\n");
        return;
    }

    printf("Enter Student Name: ");
    readLine(s.name, sizeof(s.name));

    printf("Enter Phone Number: ");
    readLine(s.phone, sizeof(s.phone));

    if (strlen(s.phone) != 10)
    {
        printf("\nPhone number must contain 10 digits!\n");
        return;
    }

    {
        int i;
        for (i = 0; i < 10; i++)
        {
            if (!isdigit((unsigned char)s.phone[i]))
            {
                printf("\nInvalid phone number!\n");
                return;
            }
        }
    }

    printf("Enter Year (1, 2 or 3): ");
    scanf("%d", &s.year);
    clearInput();

    if (s.year < 1 || s.year > 3)
    {
        printf("\nInvalid year!\n");
        return;
    }

    printf("Enter Course ID: ");
    scanf("%d", &s.course_id);
    clearInput();

    if (findCourse(s.course_id) == -1)
    {
        printf("\nCourse not found! Student cannot be added.\n");
        return;
    }

    students[studentCount] = s;
    studentCount++;

    printf("\nStudent added successfully!\n");
}

void viewStudents()
{
    int i;

    if (studentCount == 0)
    {
        printf("\nNo students available!\n");
        return;
    }

    printf("\n============================================================\n");
    printf("%-10s %-20s %-15s %-10s %-10s\n",
           "ID", "Name", "Phone", "Year", "Course ID");
    printf("============================================================\n");

    for (i = 0; i < studentCount; i++)
    {
        printf("%-10d %-20s %-15s %-10d %-10d\n",
               students[i].id,
               students[i].name,
               students[i].phone,
               students[i].year,
               students[i].course_id);
    }

    printf("============================================================\n");
}

void searchStudent()
{
    int id, index;

    printf("\nEnter Student ID to search: ");
    scanf("%d", &id);
    clearInput();

    index = findStudent(id);

    if (index == -1)
    {
        printf("\nStudent not found!\n");
    }
    else
    {
        printf("\nStudent Found!\n");
        displayStudent(index);
    }
}

void updateStudent()
{
    int id, index, choice, newCourseId, newYear, i, valid;
    char newPhone[11];

    printf("\nEnter Student ID to update: ");
    scanf("%d", &id);
    clearInput();

    index = findStudent(id);

    if (index == -1)
    {
        printf("\nStudent not found!\n");
        return;
    }

    do
    {
        printf("\n===== UPDATE STUDENT =====\n");
        printf("1. Name\n");
        printf("2. Phone\n");
        printf("3. Year\n");
        printf("4. Course ID\n");
        printf("0. Done\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice)
        {
            case 1:
                printf("Enter New Name: ");
                readLine(students[index].name,
                         sizeof(students[index].name));
                printf("\nName updated!\n");
                break;

            case 2:
                printf("Enter New Phone: ");
                readLine(newPhone, sizeof(newPhone));

                valid = (strlen(newPhone) == 10);
                for (i = 0; valid && i < 10; i++)
                {
                    if (!isdigit((unsigned char)newPhone[i]))
                    {
                        valid = 0;
                    }
                }

                if (!valid)
                {
                    printf("\nInvalid phone number! Keeping old number.\n");
                }
                else
                {
                    strcpy(students[index].phone, newPhone);
                    printf("\nPhone updated!\n");
                }
                break;
                        }
                    }

                    if (!valid)
                    {
                        printf("\nInvalid phone number! Please update again.\n");
                        break;
                    }
                }

                printf("\nPhone updated!\n");
                break;

            case 3:
                printf("Enter New Year (1, 2 or 3): ");
                scanf("%d", &newYear);
                clearInput();

                if (newYear < 1 || newYear > 3)
                {
                    printf("\nInvalid year! Year not changed.\n");
                }
                else
                {
                    students[index].year = newYear;
                    printf("\nYear updated!\n");
                }
                break;

            case 4:
                printf("Enter New Course ID: ");
                scanf("%d", &newCourseId);
                clearInput();

                if (findCourse(newCourseId) == -1)
                {
                    printf("\nCourse not found! Course ID not changed.\n");
                }
                else
                {
                    students[index].course_id = newCourseId;
                    printf("\nCourse ID updated!\n");
                }
                break;

            case 0:
                printf("\nUpdate completed!\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 0);

    printf("\nUpdated Student Details:\n");
    displayStudent(index);
}

void deleteStudent()
{
    int id, index, i;

    do
    {
        printf("\nEnter Student ID to delete (0 to stop): ");
        scanf("%d", &id);
        clearInput();

        if (id == 0)
        {
            break;
        }

        index = findStudent(id);

        if (index == -1)
        {
            printf("\nStudent not found!\n");
        }
        else
        {
            for (i = index; i < studentCount - 1; i++)
            {
                students[i] = students[i + 1];
            }

            studentCount--;

            printf("\nStudent deleted successfully!\n");
        }

    } while (id != 0);
}

void studentMenu()
{
    int choice;

    do
    {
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
                printf("\nReturning to Administration Menu...\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 0);
}
