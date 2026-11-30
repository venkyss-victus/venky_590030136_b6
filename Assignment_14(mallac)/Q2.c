/*
Program 2: Dynamic Array Sum and Average
Write a C program to dynamically allocate an array of n integers using malloc().
Read the elements and calculate and display their sum and average.
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(void)
{
    int n;
    long long sum = 0;

    printf("Enter the number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || (size_t)n > SIZE_MAX / sizeof(int))
        return 1;

    int *a = malloc((size_t)n * sizeof *a);
    if (a == NULL) {
        puts("Memory allocation failed.");
        return 1;
    }

    printf("Enter %d integers: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) {
            free(a);
            return 1;
        }
        sum += a[i];
    }

    printf("Sum: %lld\nAverage: %.2f\n", sum, (double)sum / n);
    free(a);
    return 0;
}
