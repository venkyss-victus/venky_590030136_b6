/*Write a C program to declare an integer variable and an integer pointer. Assign the address of the variable to the pointer and display the value, address, pointer value, and dereferenced value.

*/
#include <stdio.h>
int main()
{ 
    int x=40;
    int *p=&x;
    printf("the value of x is %d\n",x);
    printf("the address of x is %p\n",(void*)&x);
    printf("the value of pointer p is %p\n",(void*)p);
    printf("the dereferenced value of pointer p is %d\n",*p);
    return 0;
}