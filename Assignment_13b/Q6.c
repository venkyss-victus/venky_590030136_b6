/*
B3. Comparing Two Strings
Write a C program to compare two strings using pointers without using strcmp().
*/
#include <stdio.h>

void remove_newline(char *p)
{
    while (*p != '\0' && *p != '\n')
        p++;
    *p = '\0';
}

int main(void)
{
    char first[100], second[100];
    const char *p = first, *q = second;

    printf("Enter the first string: ");
    if (fgets(first, sizeof first, stdin) == NULL)
        return 1;
    printf("Enter the second string: ");
    if (fgets(second, sizeof second, stdin) == NULL)
        return 1;

    remove_newline(first);
    remove_newline(second);

    while (*p != '\0' && *p == *q) {
        p++;
        q++;
    }

    if (*p == *q)
        printf("The strings are equal.\n");
    else if ((unsigned char)*p < (unsigned char)*q)
        printf("The first string comes before the second.\n");
    else
        printf("The first string comes after the second.\n");

    return 0;
}
