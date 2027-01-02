#include <stdio.h>

int main(void)
{
    int pin = 2468, balance = 25000, today = 0, count = 0;
    int entered, choice, amount, tries = 3;

    do {
        printf("Enter PIN: ");
        if (scanf("%d", &entered) != 1)
            return 1;
        if (entered != pin) {
            tries--;
            if (tries > 0)
                printf("Wrong PIN. %d attempt(s) left.\n", tries);
        }
    } while (entered != pin && tries > 0);

    if (entered != pin) {
        printf("Card blocked.\n");
        return 0;
    }

    do {
        printf("1 Balance 2 Deposit 3 Withdraw 4 Change PIN 5 Exit\n");
        printf("Choice: ");
        if (scanf("%d", &choice) != 1)
            break;

        switch (choice) {
        case 1:
            printf("Balance: Rs %d\n", balance);
            break;
        case 2:
            printf("Deposit amount: ");
            scanf("%d", &amount);
            if (amount <= 0 || amount % 100 != 0) {
                printf("Deposit must be a positive multiple of 100.\n");
            } else {
                balance += amount;
                count++;
                printf("Deposited. Balance: Rs %d\n", balance);
            }
            break;
        case 3:
            printf("Withdraw amount: ");
            scanf("%d", &amount);
            if (amount <= 0 || amount % 500 != 0) {
                printf("Withdrawal must be a positive multiple of 500.\n");
            } else if (amount > balance) {
                printf("Insufficient balance.\n");
            } else if (amount > 20000 - today) {
                printf("Daily limit exceeded. You can withdraw Rs %d more today.\n", 20000 - today);
            } else {
                balance -= amount;
                today += amount;
                count++;
                int a = amount / 5000;
                int b = amount % 5000 / 1000;
                int c = amount % 1000 / 500;
                int printed = 0;
                printf("Notes: ");
                if (a > 0) {
                    printf("5000 x %d", a);
                    printed = 1;
                }
                if (b > 0) {
                    if (printed) printf(", ");
                    printf("1000 x %d", b);
                    printed = 1;
                }
                if (c > 0) {
                    if (printed) printf(", ");
                    printf("500 x %d", c);
                }
                printf("\nBalance: Rs %d\n", balance);
            }
            break;
        case 4: {
            int first, second;
            printf("New PIN: ");
            scanf("%d", &first);
            printf("Confirm: ");
            scanf("%d", &second);
            if (first < 1000 || first > 9999) {
                printf("PIN must have 4 digits.\n");
            } else if (first != second) {
                printf("PINs do not match.\n");
            } else if (first == pin) {
                printf("New PIN must differ from the old PIN.\n");
            } else {
                pin = first;
                printf("PIN changed.\n");
            }
            break;
        }
        case 5:
            printf("%d transaction(s). Goodbye.\n", count);
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}
