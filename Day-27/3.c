#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Employee {
    int id;
    char name[50];
    float basicSalary;
    float da; 
    float hra;
    float totalSalary;
} Employee;

void calculateSalary(Employee *emp) {
    emp->da = 0.40 * emp->basicSalary; // 40% of basic
    emp->hra = 0.20 * emp->basicSalary; // 20% of basic
    emp->totalSalary = emp->basicSalary + emp->da + emp->hra;
}

void addEmployee() {
    FILE *fp;
    Employee emp;
    
    fp = fopen("employees.dat", "ab+");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("Enter Employee ID: ");
    scanf("%d", &emp.id);
    printf("Enter Name: ");
    scanf("%s", emp.name);
    printf("Enter Basic Salary: ");
    scanf("%f", &emp.basicSalary);

    calculateSalary(&emp);

    fwrite(&emp, sizeof(Employee), 1, fp);
    fclose(fp);
    printf("Employee record added successfully.\n");
}

void displayEmployees() {
    FILE *fp;
    Employee emp;
    
    fp = fopen("employees.dat", "rb");
    if (fp == NULL) {
        printf("No records found or file not created.\n");
        return;
    }

    printf("\n%-10s %-20s %-15s %-15s %-15s\n", "ID", "Name", "Basic Salary", "Total Salary", "Allowances");
    printf("---------------------------------------------------------------------------\n");
    
    while (fread(&emp, sizeof(Employee), 1, fp) == 1) {
        printf("%-10d %-20s %-15.2f %-15.2f %-15.2f\n", 
               emp.id, emp.name, emp.basicSalary, emp.totalSalary, (emp.da + emp.hra));
    }
    fclose(fp);
}

void deleteEmployee() {
    FILE *fp, *ft;
    Employee emp;
    int id;
    int found = 0;

    printf("Enter Employee ID to delete: ");
    scanf("%d", &id);

    fp = fopen("employees.dat", "rb");
    if (fp == NULL) {
        printf("File not found.\n");
        return;
    }

    ft = fopen("temp.dat", "wb");
    while (fread(&emp, sizeof(Employee), 1, fp) == 1) {
        if (emp.id == id) {
            found = 1;
        } else {
            fwrite(&emp, sizeof(Employee), 1, ft);
        }
    }
    fclose(fp);
    fclose(ft);
    remove("employees.dat");
    rename("temp.dat", "employees.dat");

    if (found)
        printf("Employee with ID %d deleted successfully.\n", id);
    else
        printf("Employee with ID %d not found.\n", id);
}

void modifyEmployee() {
    FILE *fp;
    Employee emp;
    int id;
    int found = 0;

    printf("Enter Employee ID to modify: ");
    scanf("%d", &id);

    fp = fopen("employees.dat", "rb+");
    if (fp == NULL) {
        printf("File not found.\n");
        return;
    }

    while (fread(&emp, sizeof(Employee), 1, fp) == 1) {
        if (emp.id == id) {
            found = 1;
            printf("Current Basic Salary: %.2f\n", emp.basicSalary);
            printf("Enter New Basic Salary: ");
            scanf("%f", &emp.basicSalary);
            calculateSalary(&emp);

            fseek(fp, -sizeof(Employee), SEEK_CUR);
            fwrite(&emp, sizeof(Employee), 1, fp);
            printf("Record updated successfully.\n");
            break;
        }
    }
    
    if (!found)
        printf("Employee with ID %d not found.\n", id);
        
    fclose(fp);
}

int main() {
    int choice;
    while (1) {
        printf("\n--- Salary Management System ---\n");
        printf("1. Add Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Delete Employee\n");
        printf("4. Modify Employee Salary\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEmployee();
                break;
            case 2:
                displayEmployees();
                break;
            case 3:
                deleteEmployee();
                break;
            case 4:
                modifyEmployee();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}   