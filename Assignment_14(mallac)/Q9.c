/*
Program 9: Grow Array from Three Integers to Five Using calloc()
Write a C program to allocate an array of three integers using calloc().
Create a new array of five integers using calloc(), copy the old values,
accept two additional values, display the expanded array, and release both
memory blocks.
*/
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *old = calloc(3, sizeof *old);
    if (old == NULL) {
        puts("Memory allocation failed.");
        return 1;
    }

    printf("Enter three integers: ");
    for (int i = 0; i < 3; i++) {
        if (scanf("%d", &old[i]) != 1) {
            free(old);
            return 1;
        }
    }

    int *expanded = calloc(5, sizeof *expanded);
    if (expanded == NULL) {
        puts("Memory allocation failed.");
        free(old);
        return 1;
    }

    for (int i = 0; i < 3; i++)
        expanded[i] = old[i];

    printf("Enter two more integers: ");
    for (int i = 3; i < 5; i++) {
        if (scanf("%d", &expanded[i]) != 1) {
            free(old);
            free(expanded);
            return 1;
        }
    }

    printf("Expanded array:");
    for (int i = 0; i < 5; i++)
        printf(" %d", expanded[i]);
    putchar('\n');

    free(old);
    free(expanded);
    return 0;
}
