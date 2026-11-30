/*
C2. Array of Function Pointers
Write a C program to create an array of function pointers for calculating the square, cube, and factorial of a number.
*/

#include <stdio.h>

unsigned long long square(unsigned long long n)
{
    return n * n;
}

unsigned long long cube(unsigned long long n)
{
    return n * n * n;
}

unsigned long long factorial(unsigned long long n)
{
    unsigned long long result = 1;

    for (unsigned long long i = 2; i <= n; i++) {
        result *= i;
    }

    return result;
}

int main(void)
{
    int n;
    unsigned long long (*operations[3])(unsigned long long) = {
        square, cube, factorial
    };
    const char *names[3] = {"Square", "Cube", "Factorial"};

    printf("Enter an integer from 0 to 20: ");
    if (scanf("%d", &n) != 1 || n < 0 || n > 20) {
        printf("Invalid input.\n");
        return 1;
    }

    for (int i = 0; i < 3; i++) {
        printf("%s: %llu\n", names[i], operations[i]((unsigned long long)n));
    }

    return 0;
}
