/*A5. Vending Machine Finite-state Machine
• Task: Model a vending machine using enum states IDLE, COIN_INSERTED, DISPENSE, and OUT_OF_STOCK. Process commands and display state transitions.
• Key points: Enum state machine, valid transitions, and error handling.
• Implementation guidance: Write nextState(state, command, stock) and document at least five valid and invalid transitions.
*/
#include <stdio.h>

enum State {
    IDLE,
    COIN_INSERTED,
    DISPENSE,
    OUT_OF_STOCK
};

int main() {
    enum State currentState = IDLE;
    int stock = 5;
    char command;

    while (1) {

        if (stock == 0) {
            currentState = OUT_OF_STOCK;
        }

        switch (currentState) {

            case IDLE:
                printf("\nState: IDLE");
                printf("\nPress 'c' to insert coin or 'q' to quit: ");
                scanf(" %c", &command);

                if (command == 'c') {
                    currentState = COIN_INSERTED;
                }
                else if (command == 'q') {
                    printf("Machine stopped.\n");
                    return 0;
                }
                break;

            case COIN_INSERTED:
                printf("\nState: COIN_INSERTED");
                printf("\nPress 'd' to dispense: ");
                scanf(" %c", &command);

                if (command == 'd') {
                    currentState = DISPENSE;
                }
                break;

            case DISPENSE:
                printf("\nState: DISPENSE");
                printf("\nItem dispensed!\n");

                stock--;

                printf("Stock remaining: %d\n", stock);

                if (stock == 0) {
                    currentState = OUT_OF_STOCK;
                } else {
                    currentState = IDLE;
                }
                break;

            case OUT_OF_STOCK:
                printf("\nState: OUT_OF_STOCK");
                printf("\nNo items left!\n");
                return 0;
        }
    }

    return 0;
}