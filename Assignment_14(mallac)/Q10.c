/*
Program 10: Expand an Array Using malloc() and realloc()
Write a C program to allocate an array using malloc(), accept its elements,
expand its size using realloc(), accept the additional elements, display the
complete array, and release the memory.
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main(void)
{
    int n, new_size;

    printf("Enter the initial size: ");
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
    }

    printf("Enter the new total size (greater than %d): ", n);
    if (scanf("%d", &new_size) != 1 || new_size <= n ||
        (size_t)new_size > SIZE_MAX / sizeof *a) {
        free(a);
        return 1;
    }

    int *temp = realloc(a, (size_t)new_size * sizeof *a);
    if (temp == NULL) {
        puts("Memory allocation failed.");
        free(a);
        return 1;
    }
    a = temp;

    printf("Enter %d more integers: ", new_size - n);
    for (int i = n; i < new_size; i++) {
        if (scanf("%d", &a[i]) != 1) {
            free(a);
            return 1;
        }
    }

    printf("Expanded array:");
    for (int i = 0; i < new_size; i++)
        printf(" %d", a[i]);
    putchar('\n');

    free(a);
    return 0;
}
