/*
A1. Largest and Smallest Elements in an Array
Write a C program to find the largest and smallest elements in an array using pointer arithmetic.
*/
#include <stdio.h>

int main(void)
{
    int a[100], n;

    printf("Enter the number of elements (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100)
        return 1;

    printf("Enter %d integers: ", n);
    for (int *p = a; p < a + n; p++) {
        if (scanf("%d", p) != 1)
            return 1;
    }

    int largest = *a, smallest = *a;
    for (int *p = a + 1; p < a + n; p++) {
        if (*p > largest)
            largest = *p;
        if (*p < smallest)
            smallest = *p;
    }

    printf("Largest: %d\nSmallest: %d\n", largest, smallest);
    return 0;
}
