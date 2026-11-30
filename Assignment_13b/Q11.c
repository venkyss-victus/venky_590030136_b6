/*
C5. String Operations Using Function Pointers
Write a C program using a function pointer to perform string operations such as finding the string length, copying a string, and comparing two strings.
*/

#include <stdio.h>
#include <string.h>

#define MAX_SIZE 100

size_t stringLength(const char *str)
{
    size_t length = 0;

    while (*str != '\0') {
        length++;
        str++;
    }

    return length;
}

void stringCopy(char *destination, const char *source)
{
    while (*source != '\0') {
        *destination = *source;
        destination++;
        source++;
    }
    *destination = '\0';
}

int stringCompare(const char *first, const char *second)
{
    while (*first != '\0' && *first == *second) {
        first++;
        second++;
    }

    return (unsigned char)*first - (unsigned char)*second;
}

int readString(char *str)
{
    if (fgets(str, MAX_SIZE, stdin) == NULL) {
        return 0;
    }

    size_t end = strcspn(str, "\n");
    if (str[end] == '\n') {
        str[end] = '\0';
        return 1;
    }

    int next = getchar();
    return next == '\n' || next == EOF;
}

int main(void)
{
    char first[MAX_SIZE], second[MAX_SIZE], copy[MAX_SIZE];
    size_t (*length)(const char *) = stringLength;
    void (*copyString)(char *, const char *) = stringCopy;
    int (*compare)(const char *, const char *) = stringCompare;

    printf("Enter the first string: ");
    if (!readString(first)) {
        printf("Missing or too-long string.\n");
        return 1;
    }

    printf("Enter the second string: ");
    if (!readString(second)) {
        printf("Missing or too-long string.\n");
        return 1;
    }

    printf("First string length: %zu\n", length(first));
    printf("Second string length: %zu\n", length(second));

    copyString(copy, first);
    printf("Copy of first string: %s\n", copy);

    int result = compare(first, second);
    if (result == 0) {
        printf("The strings are equal.\n");
    } else if (result < 0) {
        printf("The first string comes before the second.\n");
    } else {
        printf("The first string comes after the second.\n");
    }

    return 0;
}
