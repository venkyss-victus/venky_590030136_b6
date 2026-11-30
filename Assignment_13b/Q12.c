/*
D1. Student Marks Using a Structure Pointer
Define a structure named Student containing marks in three subjects.
Write a C program using a structure pointer to calculate total marks,
average marks, and grade.
*/

#include <stdio.h>

struct Student {
    int marks[3];
};

int main(void)
{
    struct Student student;
    struct Student *ptr = &student;
    int total = 0;
    double average;
    char grade;

    for (int i = 0; i < 3; i++) {
        printf("Enter marks in subject %d (0-100): ", i + 1);

        if (scanf("%d", &ptr->marks[i]) != 1 ||
            ptr->marks[i] < 0 || ptr->marks[i] > 100) {
            printf("Invalid marks.\n");
            return 1;
        }

        total += ptr->marks[i];
    }

    average = total / 3.0;

    if (average >= 90)
        grade = 'A';
    else if (average >= 80)
        grade = 'B';
    else if (average >= 70)
        grade = 'C';
    else if (average >= 60)
        grade = 'D';
    else if (average >= 50)
        grade = 'E';
    else
        grade = 'F';

    printf("Total marks: %d out of 300\n", total);
    printf("Average marks: %.2f\n", average);
    printf("Grade: %c\n", grade);
    printf("Grading scale: A >= 90, B >= 80, C >= 70, D >= 60, E >= 50, F < 50\n");

    return 0;
}
