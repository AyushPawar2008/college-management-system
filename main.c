#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void clearInput() {
    int c = getchar();
    while (c != '\n' && c != EOF)
        c = getchar();
}

void readLine(char str[], int size) {
    if (fgets(str, size, stdin) == NULL) {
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

#include "employee.c"   
#include "course.c"     
#include "student.c"    
int main() {
    int choice;

    loadEmployees();
    loadCourses();
    loadStudents();

    do {
        printf("\n===== ADMINISTRATION =====\n");
        printf("1. Employee services\n2. Course services\n3. Student services\n0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1: employeeMenu(); break;
            case 2: courseMenu();   break;
            case 3: studentMenu();  break;
            case 0: printf("Bye\n"); break;
            default: printf("Invalid choice\n");
        }
    } while (choice != 0);

    return 0;
}