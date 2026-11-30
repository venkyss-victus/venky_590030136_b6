/*
D2. Modifying Employee Salary
Define a structure named Employee containing employee ID, name, and salary.
Write a C program to modify the employee salary using a pointer to the structure.
*/

#include <stdio.h>

struct Employee {
    int id;
    char name[50];
    double salary;
};

int main(void)
{
    struct Employee employee;
    struct Employee *ptr = &employee;
    double new_salary;

    printf("Enter employee ID: ");
    if (scanf("%d", &ptr->id) != 1)
        return 1;

    printf("Enter employee name: ");
    if (scanf(" %49[^\n]", ptr->name) != 1)
        return 1;

    printf("Enter current salary: ");
    if (scanf("%lf", &ptr->salary) != 1 || ptr->salary < 0) {
        printf("Invalid salary.\n");
        return 1;
    }

    printf("Enter new salary: ");
    if (scanf("%lf", &new_salary) != 1 || new_salary < 0) {
        printf("Invalid salary.\n");
        return 1;
    }

    printf("\nEmployee ID: %d\n", ptr->id);
    printf("Employee name: %s\n", ptr->name);
    printf("Old salary: %.2f\n", ptr->salary);
    ptr->salary = new_salary;
    printf("Updated salary: %.2f\n", ptr->salary);

    return 0;
}
