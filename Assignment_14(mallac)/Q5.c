/*
Program 5: One Dynamically Allocated struct Student
Define a structure named Student containing roll number, name, and marks.
Dynamically allocate memory for one student, read the details, display them,
and release the memory.
*/
#include <stdio.h>
#include <stdlib.h>

struct Student {
    int roll;
    char name[60];
    float marks;
};

int main(void)
{
    struct Student *student = malloc(sizeof *student);
    if (student == NULL) {
        puts("Memory allocation failed.");
        return 1;
    }

    printf("Enter roll number: ");
    if (scanf("%d", &student->roll) != 1) {
        free(student);
        return 1;
    }

    printf("Enter name: ");
    if (scanf(" %59[^\n]", student->name) != 1) {
        free(student);
        return 1;
    }

    printf("Enter marks: ");
    if (scanf("%f", &student->marks) != 1) {
        free(student);
        return 1;
    }

    printf("\nRoll number: %d\nName: %s\nMarks: %.2f\n",
           student->roll, student->name, student->marks);
    free(student);
    return 0;
}
