/*
Program 3: Zero Initialization with calloc()
Write a C program to allocate memory for n integers using calloc() and display
the initially stored values. Explain the effect of calloc() zero-initialization.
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

    printf("Initial values:");
    for (int i = 0; i < n; i++)
        printf(" %d", a[i]);
    printf("\ncalloc() sets every byte to zero, so each integer starts at 0.\n");

    free(a);
    return 0;
}
