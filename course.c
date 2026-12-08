#include <stdio.h>

#define MAX_COURSES 10

struct Course {
    int id;
    char name[50];
    int teacher_id;
};

struct Course courses[MAX_COURSES];
int courseCount = 0;

void clearInput(void) {
    int c = getchar();
    while (c != '\n' && c != EOF) {
        c = getchar();
    }
}

void readLine(char str[], int size) {
    fgets(str, size, stdin);

    int i = 0;
    while (str[i] != '\0' && str[i] != '\n') {
        i++;
    }

    if (str[i] == '\n') {
        str[i] = '\0';
    } else {
        clearInput();
    }
}

int findCourse(int id) {
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].id == id) {
            return i;
        }
    }
    return -1;
}

void loadCourses(void) {
    courseCount = 0;
}

void addCourse(struct Course *course) {
    printf("Course ID: ");
    scanf("%d", &course->id);
    clearInput();

    printf("Course name: ");
    readLine(course->name, sizeof(course->name));

    printf("Teacher ID: ");
    scanf("%d", &course->teacher_id);
    clearInput();
}

void printAllCourses(void) {
    if (courseCount == 0) {
        printf("No courses added yet\n");
        return;
    }

    printf("%-5s %-20s %-10s\n", "ID", "NAME", "Teacher ID");

    for (int i = 0; i < courseCount; i++) {
        printf("%-5d %-20s %-10d\n",
               courses[i].id,
               courses[i].name,
               courses[i].teacher_id);
    }
}

void printCourse(struct Course *course) {
    printf("ID         : %d\n", course->id);
    printf("Name       : %s\n", course->name);
    printf("Teacher ID : %d\n", course->teacher_id);
}

void courseServices(void) {
    int choice;
    int id;
    int pos;

    do {
        printf("\n====== Course Services ======\n");
        printf("1. Add\n");
        printf("2. View all\n");
        printf("3. Search by ID\n");
        printf("4. Update\n");
        printf("5. Delete\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1:
                if (courseCount == MAX_COURSES) {
                    printf("Course list is full\n");
                } else {
                    addCourse(&courses[courseCount]);
                    courseCount++;
                    printf("Course added successfully\n");
                }
                break;

            case 2:
                printAllCourses();
                break;

            case 3:
                printf("Enter course ID to search: ");
                scanf("%d", &id);
                clearInput();

                pos = findCourse(id);
                if (pos == -1) {
                    printf("Course with ID %d not found\n", id);
                } else {
                    printCourse(&courses[pos]);
                }
                break;

            case 4:
                printf("Enter course ID to update: ");
                scanf("%d", &id);
                clearInput();

                pos = findCourse(id);
                if (pos == -1) {
                    printf("Course with ID %d not found.\n", id);
                } else {
                    printCourse(&courses[pos]);

                    printf("Enter corrected course name: ");
                    readLine(courses[pos].name, sizeof(courses[pos].name));

                    printf("Enter corrected teacher ID: ");
                    scanf("%d", &courses[pos].teacher_id);
                    clearInput();

                    printf("Course updated successfully\n");
                }
                break;

            case 5:
                printf("Enter course ID to delete: ");
                scanf("%d", &id);
                clearInput();

                pos = findCourse(id);
                if (pos == -1) {
                    printf("Course with ID %d not found.\n", id);
                } else {
                    for (int i = pos; i < courseCount - 1; i++) {
                        courses[i] = courses[i + 1];
                    }
                    courseCount--;
                    printf("Course deleted successfully\n");
                }
                break;

            case 0:
                break;

            default:
                printf("You entered a wrong choice\n");
        }
    } while (choice != 0);
}