/*3. Pointer Arithmetic with an Array
Write a C program to demonstrate p++, p--, p + 2, and p - 1 using an integer array. Display the pointer values before and after each operation and explain pointer scaling.
*/
#include <stdio.h>
void display_pointer_values(int *p, int *arr_start) {
    printf("Pointer address: %p, Points to value: %d\n", (void*)p, *p);
}
int main() {
    int arr[5] = {10, 20, 30, 40, 50};
    int *p = &arr[0];

    printf("Initial pointer address: %p\n", (void*)p);
    display_pointer_values(p, arr);

    printf("\nAfter p++:\n");
    p++;
    display_pointer_values(p, arr);

    printf("\nAfter p--:\n");
    p--;
    display_pointer_values(p, arr);

    printf("\nAfter p + 2:\n");
    p = p + 2;
    display_pointer_values(p, arr);

    printf("\nAfter p - 1:\n");
    p = p - 1;
    display_pointer_values(p, arr);

    return 0;
}