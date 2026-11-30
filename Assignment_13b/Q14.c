/*
D3. Array of Structure Pointers
Define a structure named Product containing product code, product name,
quantity, and price. Write a C program using an array of structure pointers
to read and display the product details.
*/

#include <stdio.h>

#define MAX_PRODUCTS 10

struct Product {
    int code;
    char name[50];
    int quantity;
    double price;
};

int main(void)
{
    struct Product products[MAX_PRODUCTS];
    struct Product *ptr[MAX_PRODUCTS];
    int count;

    printf("Enter the number of products (1-%d): ", MAX_PRODUCTS);
    if (scanf("%d", &count) != 1 || count < 1 || count > MAX_PRODUCTS) {
        printf("Invalid number of products.\n");
        return 1;
    }

    for (int i = 0; i < count; i++) {
        ptr[i] = &products[i];

        printf("\nEnter details for product %d:\n", i + 1);

        printf("Product code: ");
        if (scanf("%d", &ptr[i]->code) != 1)
            return 1;

        printf("Product name: ");
        if (scanf(" %49[^\n]", ptr[i]->name) != 1)
            return 1;

        printf("Quantity: ");
        if (scanf("%d", &ptr[i]->quantity) != 1 || ptr[i]->quantity < 0) {
            printf("Invalid quantity.\n");
            return 1;
        }

        printf("Price: ");
        if (scanf("%lf", &ptr[i]->price) != 1 || ptr[i]->price < 0) {
            printf("Invalid price.\n");
            return 1;
        }
    }

    printf("\nProduct details:\n");
    for (int i = 0; i < count; i++) {
        printf("\nProduct %d\n", i + 1);
        printf("Code: %d\n", ptr[i]->code);
        printf("Name: %s\n", ptr[i]->name);
        printf("Quantity: %d\n", ptr[i]->quantity);
        printf("Price: %.2f\n", ptr[i]->price);
    }

    return 0;
}
