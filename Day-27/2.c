#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Employee structure
typedef struct {
    int id;
    char name[50];
    char department[50];
    float salary;
} Employee;

// Function prototypes
void addEmployee();
void displayAllEmployees();
void searchEmployee();
void deleteEmployee();
void updateEmployee();
void listByDepartment();

int main() {
    int choice;
    while (1) {
        printf("\n--- Employee Management System ---\n");
        printf("1. Add Employee\n");
        printf("2. Display All Employees\n");
        printf("3. Search Employee\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("6. List by Department\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayAllEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: listByDepartment(); break;
            case 7: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}

void addEmployee() {
    Employee emp;
    FILE *file = fopen("employees.dat", "ab"); 
    if (!file) {
        printf("Error opening file!\n");
        return;
    }
    printf("Enter Employee ID: ");
    scanf("%d", &emp.id);
    printf("Enter Name: ");
    scanf("%s", emp.name);
    printf("Enter Department: ");
    scanf("%s", emp.department);
    printf("Enter Salary: ");
    scanf("%f", &emp.salary);
    
    fwrite(&emp, sizeof(Employee), 1, file);
    fclose(file);
    printf("Employee added successfully!\n");
}

void displayAllEmployees() {
    Employee emp;
    FILE *file = fopen("employees.dat", "rb");
    if (!file) {
        printf("No records found or file error!\n");
        return;
    }
    printf("\n%-10s %-20s %-15s %-10s\n", "ID", "Name", "Department", "Salary");
    printf("------------------------------------------------------------\n");
    while (fread(&emp, sizeof(Employee), 1, file)) {
        printf("%-10d %-20s %-15s %-10.2f\n", emp.id, emp.name, emp.department, emp.salary);
    }
    fclose(file);
}

void searchEmployee() {
    int searchId;
    Employee emp;
    printf("Enter Employee ID to search: ");
    scanf("%d", &searchId);
    
    FILE *file = fopen("employees.dat", "rb");
    if (!file) {
        printf("File not found!\n");
        return;
    }
    
    int found = 0;
    while (fread(&emp, sizeof(Employee), 1, file)) {
        if (emp.id == searchId) {
            printf("\nEmployee Found:\n");
            printf("ID: %d\nName: %s\nDepartment: %s\nSalary: %.2f\n", emp.id, emp.name, emp.department, emp.salary);
            found = 1;
            break;
        }
    }
    fclose(file);
    if (!found) printf("Employee not found!\n");
}

void updateEmployee() {
    int updateId;
    float newSalary;
    Employee emp;
    printf("Enter Employee ID to update: ");
    scanf("%d", &updateId);
    printf("Enter new salary: ");
    scanf("%f", &newSalary);
    
    FILE *file = fopen("employees.dat", "rb+"); 
    if (!file) {
        printf("File not found!\n");
        return;
    }
    
    int found = 0;
    while (fread(&emp, sizeof(Employee), 1, file)) {
        if (emp.id == updateId) {
            emp.salary = newSalary;
            fseek(file, -sizeof(Employee), SEEK_CUR);
            fwrite(&emp, sizeof(Employee), 1, file);
            printf("Salary updated successfully!\n");
            found = 1;
            break;
        }
    }
    fclose(file);
    if (!found) printf("Employee not found!\n");
}

void deleteEmployee() {
    int delId;
    Employee emp;
    printf("Enter Employee ID to delete: ");
    scanf("%d", &delId);
    
    FILE *file = fopen("employees.dat", "rb");
    if (!file) {
        printf("File not found!\n");
        return;
    }
    
    FILE *tempFile = fopen("temp.dat", "wb");
    if (!tempFile) {
        fclose(file);
        printf("Error creating temp file!\n");
        return;
    }
    
    int found = 0;
    while (fread(&emp, sizeof(Employee), 1, file)) {
        if (emp.id == delId) {
            found = 1;
        } else {
            fwrite(&emp, sizeof(Employee), 1, tempFile);
        }
    }
    fclose(file);
    fclose(tempFile);
    
    if (found) {
        remove("employees.dat");
        rename("temp.dat", "employees.dat");
        printf("Employee deleted successfully!\n");
    } else {
        remove("temp.dat");
        printf("Employee not found!\n");
    }
}

void listByDepartment() {
    char dept[50];
    Employee emp;
    printf("Enter Department Name: ");
    scanf("%s", dept);
    
    FILE *file = fopen("employees.dat", "rb");
    if (!file) {
        printf("File not found!\n");
        return;
    }
    
    int found = 0;
    printf("\nEmployees in %s:\n", dept);
    while (fread(&emp, sizeof(Employee), 1, file)) {
        if (strcmp(emp.department, dept) == 0) {
            printf("ID: %d, Name: %s, Salary: %.2f\n", emp.id, emp.name, emp.salary);
            found = 1;
        }
    }
    fclose(file);
    if (!found) printf("No employees found in this department.\n");
}    