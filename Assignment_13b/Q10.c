/*
C4. Sorting Using Comparison Functions
Write a C program to sort an array in ascending or descending order by passing different comparison functions through function pointers.
*/

#include <stdio.h>

#define MAX_SIZE 100

int ascending(int left, int right)
{
    return left > right;
}

int descending(int left, int right)
{
    return left < right;
}

void sort(int array[], int size, int (*shouldSwap)(int, int))
{
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - 1 - i; j++) {
            if (shouldSwap(array[j], array[j + 1])) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

int main(void)
{
    int array[MAX_SIZE];
    int size, choice;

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

    printf("Choose 1 for ascending or 2 for descending: ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Invalid choice.\n");
        return 1;
    }

    if (choice == 1) {
        sort(array, size, ascending);
    } else {
        sort(array, size, descending);
    }

    printf("Sorted array:");
    for (int i = 0; i < size; i++) {
        printf(" %d", array[i]);
    }
    printf("\n");

    return 0;
}
