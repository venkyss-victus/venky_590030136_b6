/*A4. Menu-driven Calculator
• Task: Create enum MenuChoice for ADD, SUBTRACT, MULTIPLY, DIVIDE, and EXIT. Use it to control a calculator loop.
• Key points: Enums in menus, loop termination, and division-by-zero checking.
• Implementation guidance: Assign explicit values when menu numbers must match input. Handle EXIT before performing arithmetic
*/
#include <stdio.h>

enum MenuChoice {
    ADD = 1,
    SUBTRACT,
    MULTIPLY,
    DIVIDE,
    EXIT
};

void perform(enum MenuChoice choice, float num1, float num2) {
    switch(choice) {
        case ADD:
            printf("Result: %.2f\n", num1 + num2);
            break;
        case SUBTRACT:
            printf("Result: %.2f\n", num1 - num2);
            break;
        case MULTIPLY:
            printf("Result: %.2f\n", num1 * num2);
            break;
        case DIVIDE:
            if(num2 != 0) {
                printf("Result: %.2f\n", num1 / num2);
            } else {
                printf("Error: Division by zero is not allowed.\n");
            }
            break;
        default:
            break;
    }
}

int main() {
    int choice;
    float num1, num2;

    while(1) {
        printf("\n--- Calculator Menu ---\n");
        printf("1. Add\n2. Subtract\n3. Multiply\n4. Divide\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if(choice == EXIT) {
            printf("Exiting calculator. Goodbye!\n");
            break;
        }

        if(choice < ADD || choice > EXIT) {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        printf("Enter two numbers: ");
        scanf("%f %f", &num1, &num2);

        perform((enum MenuChoice)choice, num1, num2);
    }

    return 0;
}