/*
Program 7: Function Returning an Array
Write a C program in which a function dynamically allocates an integer array
and returns its address to the calling function. Display the returned array
and release the allocated memory.
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int *create_array(int n)
{
    int *a = malloc((size_t)n * sizeof *a);
    if (a == NULL)
        return NULL;

    for (int i = 0; i < n; i++)
        a[i] = i + 1;

    return a;
}

int main(void)
{
    int n;

    printf("Enter the number of elements: ");
    if (scanf("%d", &n) != 1 || n <= 0 || (size_t)n > SIZE_MAX / sizeof(int))
        return 1;

    int *a = create_array(n);
    if (a == NULL) {
        puts("Memory allocation failed.");
        return 1;
    }

    printf("Returned array:");
    for (int i = 0; i < n; i++)
        printf(" %d", a[i]);
    putchar('\n');

    free(a);
    return 0;
}
