#include <stdio.h>
#include <string.h>

struct Student {
    int rollNo;
    char name[50];
    float marks[5];
    float total;
    float percentage;
    char grade[10];
};

int main() {
    struct Student s;

    printf("Enter Roll Number: ");
    scanf("%d", &s.rollNo);
    
    printf("Enter Student Name: ");
    scanf("%s", s.name);

    printf("Enter marks for 5 subjects:\n");
    s.total = 0;
    for (int i = 0; i < 5; i++) {
        printf("Subject %d: ", i + 1);
        scanf("%f", &s.marks[i]);

        if (s.marks[i] < 0 || s.marks[i] > 100) {
            printf("Invalid marks! Please enter between 0 and 100.\n");
            i--; 
            continue;
        }
        s.total += s.marks[i];
    }

    s.percentage = (s.total / 500.0) * 100;

    if (s.percentage >= 90) {
        strcpy(s.grade, "A+");
    } else if (s.percentage >= 80) {
        strcpy(s.grade, "A");
    } else if (s.percentage >= 70) {
        strcpy(s.grade, "B+");
    } else if (s.percentage >= 60) {
        strcpy(s.grade, "B");
    } else if (s.percentage >= 50) {
        strcpy(s.grade, "C");
    } else if (s.percentage >= 40) {
        strcpy(s.grade, "D");
    } else {
        strcpy(s.grade, "F");
    }

    printf("\n----------------------------------------\n");
    printf("            STUDENT MARKSHEET\n");
    printf("----------------------------------------\n");
    printf("Roll No: %d\n", s.rollNo);
    printf("Name: %s\n", s.name);
    printf("----------------------------------------\n");
    printf("Subject\t\tMarks\n");
    printf("----------------------------------------\n");
    for (int i = 0; i < 5; i++) {
        printf("Subject %d\t\t%.2f\n", i + 1, s.marks[i]);
    }
    printf("----------------------------------------\n");
    printf("Total Marks: %.2f / 500\n", s.total);
    printf("Percentage: %.2f%%\n", s.percentage);
    printf("Grade: %s\n", s.grade);
    printf("----------------------------------------\n");

    return 0;
}   