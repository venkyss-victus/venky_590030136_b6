/*
Program 8: Allocation via Double Pointer for an Array
Write a C program that allocates memory for an integer array inside a function
using a double pointer (int **). Initialize the array in the function, display
it in main(), and release the memory.
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void allocate_array(int **a, int n)
{
    *a = malloc((size_t)n * sizeof **a);
    if (*a == NULL)
        return;

    for (int i = 0; i < n; i++)
        (*a)[i] = i + 1;
}

int main(void)
{
    int n;
    int *a = NULL;

    printf("Enter the number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || (size_t)n > SIZE_MAX / sizeof(int))
        return 1;

    allocate_array(&a, n);
    if (a == NULL) {
        puts("Memory allocation failed.");
        return 1;
    }

    printf("Array:");
    for (int i = 0; i < n; i++)
        printf(" %d", a[i]);
    putchar('\n');

    free(a);
    return 0;
}
