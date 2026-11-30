/*
A2. Row and Column Sum of a Matrix
Write a C program to find the sum of each row and each column of a matrix using pointers.
*/
#include <stdio.h>

#define MAX 10

int main(void)
{
    int matrix[MAX][MAX], rows, cols;
    int (*p)[MAX] = matrix;

    printf("Enter rows and columns (1-10 each): ");
    if (scanf("%d %d", &rows, &cols) != 2 ||
        rows < 1 || rows > MAX || cols < 1 || cols > MAX)
        return 1;

    printf("Enter the matrix elements row by row:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", *(p + i) + j) != 1)
                return 1;
        }
    }

    for (int i = 0; i < rows; i++) {
        long long sum = 0;
        for (int j = 0; j < cols; j++)
            sum += *(*(p + i) + j);
        printf("Row %d sum: %lld\n", i + 1, sum);
    }

    for (int j = 0; j < cols; j++) {
        long long sum = 0;
        for (int i = 0; i < rows; i++)
            sum += *(*(p + i) + j);
        printf("Column %d sum: %lld\n", j + 1, sum);
    }

    return 0;
}
