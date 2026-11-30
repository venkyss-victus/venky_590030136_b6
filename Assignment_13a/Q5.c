/*5. Remove Duplicate Elements
Write a C program to read a one-dimensional integer array and define the function:
void remove_duplicates(int *arr, int n, int *result, int *new_size);
Store only the distinct elements in result, return the number of distinct elements through new_size, and preserve the original order of the elements. Use pointer notation to access the array elements.
*/
#include <stdio.h>
void remove_duplicates(int *arr, int n, int *result, int *new_size,int *num_dups)
    {
        *new_size = 0;
        *num_dups = 0;
        for(int i = 0; i<n;i++)
        {
            int duplicate=0;
            for(int j=0;j<*new_size;j++)
            {
                if(arr[i]==result[j])
                {
                    duplicate=1;
                    (*num_dups)++;
                    break;
                }
            }
            if(!duplicate)
            {
                result[*new_size]=arr[i];
                (*new_size)++;
            }
        }
    }
    int main()
    {
        int arr[100],result[100];
        int n,new_size,num_dups;
        printf("Enter the number of elements in the array: ");
        scanf("%d",&n);
        printf("Enter %d elements:\n",n);
    for(int i=0;i<n;i++)
    {
        scanf("%d",&arr[i]);
        
    }
    remove_duplicates(arr,n,result,&new_size,&num_dups);
    printf("Array after removing the duplicates: ");
    for(int i=0;i<new_size;i++)
    {
        printf("%d ",result[i]);
    }
     printf("\nCount of duplicate elements: %d\n", num_dups);
    return 0;
   
}