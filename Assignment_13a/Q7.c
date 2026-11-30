/*7. Pointer to Pointer
Write a C program to declare an integer variable, a pointer to the variable, and a pointer to that pointer. Display the value using x, *p, and **pp, along with the relevant addresses.
*/
#include <stdio.h>
int main(void)
{
    int x=10;
    int *p=&x;
    int **pp=&p;
    printf("value of x: %d\nvalue of *p: %d\nvalue of **pp: %d\naddress of x: %p\naddress of p: %p\naddress of pp: %p\n", x, *p, **pp, (void*)&x, (void*)p, (void*)pp);
    return 0;
}