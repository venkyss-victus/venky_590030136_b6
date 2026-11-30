/*2. Modifying a Variable through a Pointer
Write a C program to read an integer value and modify it through a pointer. Increase the value by 10 using the pointer and display the original and modified values.
*/
#include <stdio.h>
void update_value(int *ptr){
    *ptr=*ptr + 10;
}
intm main(){
    int num=50;
    int *ptr=&num;
    printf("Original value of num: %d\n",*ptr);
    update_value(ptr);
    printf("Modified value of num: %d\n",*ptr);
    return 0;
}