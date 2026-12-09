#define MAX_COURSES 100

struct Course {
    int id;
    char name[50];
    int duration_months;
    int fees;
    int teacher_id;
};

struct Course courses[MAX_COURSES];
int courseCount = 0;

int findCourse(int id) {
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].id == id) {
            return i;
        }
    }
    return -1;
}

void loadCourses() {
    courses[0] = (struct Course){101, "BCA",   36,  90000, 1};
    courses[1] = (struct Course){102, "BBA",   36,  80000, 2};
    courses[2] = (struct Course){103, "MCA",   24, 120000, 3};
    courses[3] = (struct Course){104, "B.Com", 36,  60000, 4};
    courseCount = 4;
}

void addCourse() {
    struct Course course;

    if (courseCount >= MAX_COURSES) {
        printf("Course list is full.\n");
        return;
    }

    printf("Course ID: ");
    scanf("%d", &course.id);
    clearInput();

    if (findCourse(course.id) != -1) {
        printf("A course with ID %d already exists.\n", course.id);
        return;
    }

    printf("Course name: ");
    readLine(course.name, sizeof(course.name));

    printf("Duration (months): ");
    scanf("%d", &course.duration_months);
    clearInput();

    printf("Fees: ");
    scanf("%d", &course.fees);
    clearInput();

    printf("Teacher ID: ");
    scanf("%d", &course.teacher_id);
    clearInput();

    if (findEmployee(course.teacher_id) == -1) {
        printf("Teacher with ID %d not found.\n", course.teacher_id);
        return;
    }

    courses[courseCount] = course;
    courseCount++;

    printf("Course added successfully.\n");
}

void printCourse(struct Course *course) {
    printf("ID         : %d\n", course->id);
    printf("Name       : %s\n", course->name);
    printf("Duration   : %d months\n", course->duration_months);
    printf("Fees       : %d\n", course->fees);
    printf("Teacher ID : %d\n", course->teacher_id);
}

void printAllCourses() {
    if (courseCount == 0) {
        printf("No courses added yet.\n");
        return;
    }

    printf("%-8s %-20s %-12s %-10s %-10s\n",
           "ID", "NAME", "DURATION", "FEES", "TEACHER ID");

    for (int i = 0; i < courseCount; i++) {
        printf("%-8d %-20s %-12d %-10d %-10d\n",
               courses[i].id,
               courses[i].name,
               courses[i].duration_months,
               courses[i].fees,
               courses[i].teacher_id);
    }
}

void searchCourse() {
    int id, pos;

    printf("Enter course ID to search: ");
    scanf("%d", &id);
    clearInput();

    pos = findCourse(id);
    if (pos == -1) {
        printf("Course with ID %d not found.\n", id);
        return;
    }
    printCourse(&courses[pos]);
}

void updateCourse() {
    int id, pos, choice, teacher;

    printf("Enter course ID to update: ");
    scanf("%d", &id);
    clearInput();

    pos = findCourse(id);
    if (pos == -1) {
        printf("Course with ID %d not found.\n", id);
        return;
    }

    do {
        printf("\nUpdate course ID %d:\n", id);
        printf("1. Name\n2. Duration (months)\n3. Fees\n4. Teacher ID\n0. Done\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1:
                printf("Course name: ");
                readLine(courses[pos].name, sizeof(courses[pos].name));
                break;
            case 2:
                printf("Duration (months): ");
                scanf("%d", &courses[pos].duration_months);
                clearInput();
                break;
            case 3:
                printf("Fees: ");
                scanf("%d", &courses[pos].fees);
                clearInput();
                break;
            case 4:
                printf("Teacher ID: ");
                scanf("%d", &teacher);
                clearInput();
                if (findEmployee(teacher) == -1)
                    printf("Teacher with ID %d not found.\n", teacher);
                else
                    courses[pos].teacher_id = teacher;
                break;
            case 0:
                printf("Update finished.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        
    } while (choice != 0);

    printf("\nUpdated course:\n");
    printCourse(&courses[pos]);
}

void deleteCourse() {
    int choice, id, pos;

    do {
        printf("\n1. Delete a course\n0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1:
                printf("Enter course ID to delete: ");
                scanf("%d", &id);
                clearInput();

                pos = findCourse(id);
                if (pos == -1) {
                    printf("Course with ID %d not found.\n", id);
                    break;
                }

                for (int i = pos; i < courseCount - 1; i++) {
                    courses[i] = courses[i + 1];
                }
                courseCount--;
                printf("Course with ID %d deleted successfully.\n", id);
                break;
            case 0:
                printf("Exiting delete...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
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