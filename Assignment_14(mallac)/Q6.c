/*
Program 6: Dynamic Array of Student Records
Define a structure named Student containing roll number, name, and marks.
Dynamically allocate memory for n student records, read and display their
details, and find the student with the highest marks.
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

struct Student {
    int roll;
    char name[60];
    float marks;
};

int main(void)
{
    int n;

    printf("Enter the number of students: ");
    if (scanf("%d", &n) != 1 || n <= 0 ||
        (size_t)n > SIZE_MAX / sizeof(struct Student))
        return 1;

    struct Student *a = malloc((size_t)n * sizeof *a);
    if (a == NULL) {
        puts("Memory allocation failed.");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        printf("\nStudent %d\nEnter roll number: ", i + 1);
        if (scanf("%d", &a[i].roll) != 1) {
            free(a);
            return 1;
        }
        printf("Enter name: ");
        if (scanf(" %59[^\n]", a[i].name) != 1) {
            free(a);
            return 1;
        }
        printf("Enter marks: ");
        if (scanf("%f", &a[i].marks) != 1) {
            free(a);
            return 1;
        }
    }

    int top = 0;
    puts("\nStudent records:");
    for (int i = 0; i < n; i++) {
        printf("%d | %s | %.2f\n", a[i].roll, a[i].name, a[i].marks);
        if (a[i].marks > a[top].marks)
            top = i;
    }

    printf("Highest marks: %s (roll %d), %.2f\n",
           a[top].name, a[top].roll, a[top].marks);
    free(a);
    return 0;
}
