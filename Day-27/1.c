#include <stdio.h>
#include <string.h>

struct Student {
    int id;
    char name[50];
    float gpa;
};

void addStudent(struct Student students[], int *count) {
    if (*count >= 100) {
        printf("Maximum students reached.\n");
        return;
    }
    printf("Enter ID: ");
    scanf("%d", &students[*count].id);
    printf("Enter Name: ");
    scanf("%s", students[*count].name);
    printf("Enter GPA: ");
    scanf("%f", &students[*count].gpa);
    (*count)++;
    printf("Student added.\n");
}

void displayStudents(struct Student students[], int count) {
    for (int i = 0; i < count; i++) {
        printf("ID: %d, Name: %s, GPA: %.2f\n", students[i].id, students[i].name, students[i].gpa);
    }
}

int main() {
    struct Student students[100];
    int count = 0;
    int choice;

    while (1) {
        printf("\n1. Add Student\n2. Display All\n3. Exit\nChoice: ");
        scanf("%d", &choice);
        if (choice == 1) addStudent(students, &count);
        else if (choice == 2) displayStudents(students, count);
        else if (choice == 3) break;
    }
    return 0;
}   