#include <stdio.h>

static double add(double a, double b)      { return a + b; }
static double subtract(double a, double b) { return a - b; }
static double multiply(double a, double b){ return a * b; }
static double divide(double a, double b)   { return a / b; }
static int modulus(int a, int b)           { return a % b; }

static void display_menu(void)
{
    puts("\n========== MENU-DRIVEN CALCULATOR ==========");
    puts("1. Addition       (+)");
    puts("2. Subtraction    (-)");
    puts("3. Multiplication (*)");
    puts("4. Division      (/)");
    puts("5. Modulus       (%)");
    puts("6. Exit");
    puts("============================================");
}

static int read_two_numbers(double *a, double *b)
{
    printf("Enter two numbers: ");
    if (scanf("%lf %lf", a, b) != 2) {
        puts("Invalid input. Please enter numeric values.");
        return 0;
    }
    return 1;
}

static int read_two_integers(int *a, int *b)
{
    printf("Enter two integers: ");
    if (scanf("%d %d", a, b) != 2) {
        puts("Invalid input. Please enter integer values.");
        return 0;
    }
    return 1;
}

int main(void)
{
    int choice, x, y;
    double a, b;

    for (;;) {
        display_menu();
        printf("Enter your choice (1-6): ");

        if (scanf("%d", &choice) != 1) {
            puts("\nInput error: please restart and enter a menu number.");
            return 1;
        }

        switch (choice) {
            case 1:
                if (!read_two_numbers(&a, &b)) return 1;
                printf("Result: %.2f\n", add(a, b));
                break;
            case 2:
                if (!read_two_numbers(&a, &b)) return 1;
                printf("Result: %.2f\n", subtract(a, b));
                break;
            case 3:
                if (!read_two_numbers(&a, &b)) return 1;
                printf("Result: %.2f\n", multiply(a, b));
                break;
            case 4:
                if (!read_two_numbers(&a, &b)) return 1;
                if (b == 0.0)
                    puts("Error: division by zero is not allowed.");
                else
                    printf("Result: %.2f\n", divide(a, b));
                break;
            case 5:
                if (!read_two_integers(&x, &y)) return 1;
                if (y == 0)
                    puts("Error: modulus by zero is not allowed.");
                else
                    printf("Remainder: %d\n", modulus(x, y));
                break;
            case 6:
                puts("Calculator closed. Thank you!");
                return 0;
            default:
                puts("Invalid choice. Please select a number from 1 to 6.");
        }
    }
}
