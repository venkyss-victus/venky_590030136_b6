/*
B2. Copying a String
Write a C program to copy one string into another using pointers without using strcpy().
*/
#include <stdio.h>

int main(void)
{
    char source[100], destination[100];
    const char *src = source;
    char *dest = destination;

    printf("Enter a string: ");
    if (fgets(source, sizeof source, stdin) == NULL)
        return 1;

    while (*src != '\0' && *src != '\n')
        *dest++ = *src++;
    *dest = '\0';

    printf("Copied string: %s\n", destination);
    return 0;
}
