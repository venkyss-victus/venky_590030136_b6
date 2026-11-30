/*
B1. Length of a String
Write a C program to find the length of a string using a character pointer without using strlen().
*/
#include <stdio.h>

int main(void)
{
    char str[100];
    size_t length = 0;

    printf("Enter a string: ");
    if (fgets(str, sizeof str, stdin) == NULL)
        return 1;

    for (const char *p = str; *p != '\0' && *p != '\n'; p++)
        length++;

    printf("Length: %zu\n", length);
    return 0;
}
