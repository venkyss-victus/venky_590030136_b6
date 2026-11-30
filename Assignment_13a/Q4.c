/*4. Separate Even and Odd Elements
Write a C program to read a one-dimensional integer array and define the function: void separate_elements(int *arr, int n, int *even, int *even_count, int *odd, int *odd_count);
Store even and odd elements in separate arrays and return their counts using pointer parameters. Display the original array, even elements, odd elements, and their respective counts.5. Function with Multiple Pointer Parameters.
*/
#include <stdio.h>
void separate_elements(int *arr, int n, int *even, int *even_count, int *odd, int *odd_count){

    *even_count=0;
    *odd_count=0;
    for(int i=0;i<n;i++)
    {
        if(arr[i]%2==0)
        {
            even[*even_count]=arr[i];
            (*even_count)++; 
        }
        else
        {
            odd[*odd_count]=arr[i];
            (*odd_count)++;
        }
    }
}

int main()
{
    int arr[100], even[100], odd[100];
    int n, even_count, odd_count;

    printf("Enter the number of elements in the array: ");
    scanf("%d", &n);

    printf("Enter %d elements:\n", n);
    for(int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    separate_elements(arr, n, even, &even_count, odd, &odd_count);

    printf("Original array: ");
    for(int i = 0; i < n; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Even elements: ");
    for(int i = 0; i < even_count; i++)
    {
        printf("%d ", even[i]);
    }
    printf("\nCount of even elements: %d\n", even_count);

    printf("Odd elements: ");
    for(int i = 0; i < odd_count; i++)
    {
        printf("%d ", odd[i]);
    }
    printf("\nCount of odd elements: %d\n", odd_count);

    return 0; 
}