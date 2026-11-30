/*
Program 11: Dynamic 2D Matrix for Display
Write a C program to dynamically allocate memory for a two-dimensional matrix
using an int **, accept its elements, display the matrix, and correctly release
every allocated memory block.
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void free_matrix(int **matrix, int rows)
{
    for (int i = 0; i < rows; i++)
        free(matrix[i]);
    free(matrix);
}

int main(void)
{
    int rows, cols;

    printf("Enter the number of rows and columns: ");
    if (scanf("%d %d", &rows, &cols) != 2 || rows <= 0 || cols <= 0 ||
        (size_t)rows > SIZE_MAX / sizeof(int *) ||
        (size_t)cols > SIZE_MAX / sizeof(int))
        return 1;

    int **matrix = malloc((size_t)rows * sizeof *matrix);
    if (matrix == NULL) {
        puts("Memory allocation failed.");
        return 1;
    }

    for (int i = 0; i < rows; i++) {
        matrix[i] = malloc((size_t)cols * sizeof *matrix[i]);
        if (matrix[i] == NULL) {
            puts("Memory allocation failed.");
            free_matrix(matrix, i);
            return 1;
        }
    }

    puts("Enter the matrix elements row by row:");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", &matrix[i][j]) != 1) {
                free_matrix(matrix, rows);
                return 1;
            }
        }
    }

    puts("Matrix:");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%d%c", matrix[i][j], j == cols - 1 ? '\n' : ' ');
    }

    free_matrix(matrix, rows);
    return 0;
}
