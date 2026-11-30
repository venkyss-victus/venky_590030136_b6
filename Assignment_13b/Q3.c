/*
A3. Transpose of a Matrix
Write a C program to find the transpose of a matrix using a pointer to an array.
*/
#include <stdio.h>

#define MAX 10

int main(void)
{
    int matrix[MAX][MAX], transpose[MAX][MAX], rows, cols;
    int (*p)[MAX] = matrix;
    int (*t)[MAX] = transpose;

    printf("Enter rows and columns (1-10 each): ");
    if (scanf("%d %d", &rows, &cols) != 2 ||
        rows < 1 || rows > MAX || cols < 1 || cols > MAX)
        return 1;

    printf("Enter the matrix elements row by row:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", *(p + i) + j) != 1)
                return 1;
            *(*(t + j) + i) = *(*(p + i) + j);
        }
    }

    printf("Transpose:\n");
    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++)
            printf("%d%s", *(*(t + i) + j), j == rows - 1 ? "\n" : " ");
    }

    return 0;
}
