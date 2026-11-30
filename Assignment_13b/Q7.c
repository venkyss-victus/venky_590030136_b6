/*
C1. Function Pointer for Addition
Write a C program to declare a pointer to a function that accepts two integers and returns their sum.
*/

#include <limits.h>
#include <stdio.h>

int add(int a, int b)
{
    return a + b;
}

int main(void)
{
    int a, b;
    int (*operation)(int, int) = add;

    printf("Enter two integers: ");
    if (scanf("%d %d", &a, &b) != 2) {
        printf("Invalid input.\n");
        return 1;
    }

    if ((b > 0 && a > INT_MAX - b) ||
        (b < 0 && a < INT_MIN - b)) {
        printf("The sum is outside the integer range.\n");
        return 1;
    }

    printf("Sum: %d\n", operation(a, b));
    return 0;
}
