/*
6. Count Special Elements in a Matrix

Write a C program to read the elements of a two-dimensional integer matrix
and define the following function:

void count_elements(int rows, int cols, int matrix[rows][cols],
                    int *positive, int *negative, int *zero, int *even)

The function must count and return the number of Positive elements,
Negative elements, Zero elements and Even elements. Use pointer parameters
to return all four counts. Access the matrix elements using pointer notation
and display the results in the main() function.
*/

#include <stdio.h>

void count_elements(int rows, int cols, int matrix[rows][cols],
                    int *positive, int *negative, int *zero, int *even) {
    
    *positive = 0;
    *negative = 0;
    *zero = 0;
    *even = 0;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            int value = *(*(matrix + i) + j);

            if (value > 0)
                (*positive)++;
            else if (value < 0)
                (*negative)++;
            else
                (*zero)++;

            if (value % 2 == 0)
                (*even)++;
        }
    }
}

int main() {
    int rows, cols;
    int positive, negative, zero, even;

    printf("Enter number of rows and columns: ");
    scanf("%d %d", &rows, &cols);

    int matrix[rows][cols];

    printf("Enter matrix elements:\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", (*(matrix + i) + j));
        }
    }

    count_elements(rows, cols, matrix,
                   &positive, &negative, &zero, &even);

    printf("\nPositive elements = %d\n", positive);
    printf("Negative elements = %d\n", negative);
    printf("Zero elements = %d\n", zero);
    printf("Even elements = %d\n", even);

    return 0;
}
