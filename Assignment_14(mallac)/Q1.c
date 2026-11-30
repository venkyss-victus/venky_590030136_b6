/*
Program 1: Allocate One Integer
Write a C program to dynamically allocate memory for one integer, accept its value, display it, and release the allocated memory using free().
*/
#include <stdio.h>
#include <stdlib.h>

int main() {
    int *ptr = (int *)malloc(sizeof(int));
    if (ptr == NULL) {
        printf("Memory allocation failed\n");
        return 1;
     }

    printf("Enter an integer:1 ");
    scanf("%d", ptr);
   
    
    printf("You entered: (malloc) %d\n", *ptr);

    free(ptr);
    return 0;
    }
    