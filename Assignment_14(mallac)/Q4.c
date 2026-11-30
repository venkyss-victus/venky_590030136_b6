/*
Program 4: Largest and Smallest with calloc()
Write a C program to allocate an integer array using calloc(), read its
elements, and find and display the largest and smallest elements.
*/
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;

    printf("Enter the number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0)
        return 1;

    int *a = calloc((size_t)n, sizeof *a);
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
    }

    int largest = a[0];
    int smallest = a[0];
    for (int i = 1; i < n; i++) {
        if (a[i] > largest)
            largest = a[i];
        if (a[i] < smallest)
            smallest = a[i];
    }

    printf("Largest: %d\nSmallest: %d\n", largest, smallest);
    free(a);
    return 0;
}
