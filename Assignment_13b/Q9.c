/*
C3. Searching Using a Function Pointer
Write a C program to use a function pointer for searching an element in an array using linear search.
*/

#include <stdio.h>

#define MAX_SIZE 100

int linearSearch(const int array[], int size, int target)
{
    for (int i = 0; i < size; i++) {
        if (array[i] == target) {
            return i;
        }
    }

    return -1;
}

int main(void)
{
    int array[MAX_SIZE];
    int size, target, index;
    int (*search)(const int [], int, int) = linearSearch;

    printf("Enter the number of elements (1-%d): ", MAX_SIZE);
    if (scanf("%d", &size) != 1 || size < 1 || size > MAX_SIZE) {
        printf("Invalid array size.\n");
        return 1;
    }

    printf("Enter %d integers: ", size);
    for (int i = 0; i < size; i++) {
        if (scanf("%d", &array[i]) != 1) {
            printf("Invalid array element.\n");
            return 1;
        }
    }

    printf("Enter the element to search for: ");
    if (scanf("%d", &target) != 1) {
        printf("Invalid target.\n");
        return 1;
    }

    index = search(array, size, target);
    if (index == -1) {
        printf("Element not found.\n");
    } else {
        printf("Element found at position %d.\n", index + 1);
    }

    return 0;
}
