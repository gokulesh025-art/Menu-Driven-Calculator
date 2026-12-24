#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_SIZE 128

static double add(double a, double b)      { return a + b; }
static double subtract(double a, double b) { return a - b; }
static double multiply(double a, double b) { return a * b; }
static double divide(double a, double b)   { return a / b; }
static int modulus(int a, int b)           { return a % b; }

/* Read one complete line. Return 1 on success, 0 on EOF, -1 if too long. */
static int read_line(const char *prompt, char *buffer, size_t size)
{
    int ch;
    size_t length;
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) return 0;
    length = strlen(buffer);
    if (length > 0 && buffer[length - 1] != '\n' && !feof(stdin)) {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
        return -1;
    }
    return 1;
}

static int only_spaces(const char *text)
{
    while (*text != '\0') {
        if (!isspace((unsigned char)*text)) return 0;
        ++text;
    }
    return 1;
}

static int read_choice(int *choice)
{
    char line[INPUT_SIZE], *end;
    long value;
    int status = read_line("Enter your choice (1-6): ", line, sizeof line);
    if (status != 1) return status;

    errno = 0;
    value = strtol(line, &end, 10);
    if (end == line || errno == ERANGE || !only_spaces(end) ||
        value < 1 || value > 6) return -1;

    *choice = (int)value;
    return 1;
}

static int read_two_numbers(double *a, double *b)
{
    char line[INPUT_SIZE], *end;
    int status = read_line("Enter two numbers: ", line, sizeof line);
    if (status != 1) return status;

    errno = 0;
    *a = strtod(line, &end);
    if (end == line || errno == ERANGE) return -1;

    while (isspace((unsigned char)*end)) ++end;
    if (*end == '\0') return -1;

    {
        char *second_start = end;
        errno = 0;
        *b = strtod(second_start, &end);
        if (end == second_start || errno == ERANGE || !only_spaces(end))
            return -1;
    }
    return 1;
}

static int read_two_integers(int *a, int *b)
{
    char line[INPUT_SIZE], *end;
    long first, second;
    int status = read_line("Enter two integers: ", line, sizeof line);
    if (status != 1) return status;

    errno = 0;
    first = strtol(line, &end, 10);
    if (end == line || errno == ERANGE || first < INT_MIN || first > INT_MAX)
        return -1;

    while (isspace((unsigned char)*end)) ++end;
    if (*end == '\0') return -1;

    {
        char *second_start = end;
        errno = 0;
        second = strtol(second_start, &end, 10);
        if (end == second_start || errno == ERANGE ||
            second < INT_MIN || second > INT_MAX || !only_spaces(end))
            return -1;
    }

    *a = (int)first;
    *b = (int)second;
    return 1;
}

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

int main(void)
{
    int choice = 0, x, y, status;
    double a, b;

    do {
        display_menu();
        status = read_choice(&choice);

        if (status == 0) {
            puts("\nInput ended. Calculator closed.");
            return 0;
        }
        if (status == -1) {
            puts("Invalid choice. Enter a whole number from 1 to 6.");
            continue;
        }

        switch (choice) {
            case 1:
            case 2:
            case 3:
            case 4:
                status = read_two_numbers(&a, &b);
                if (status == 0) {
                    puts("\nInput ended. Calculator closed.");
                    return 0;
                }
                if (status == -1) {
                    puts("Invalid input. Enter exactly two valid numbers.");
                    break;
                }
                if (choice == 1) printf("Result: %.2f\n", add(a, b));
                else if (choice == 2) printf("Result: %.2f\n", subtract(a, b));
                else if (choice == 3) printf("Result: %.2f\n", multiply(a, b));
                else if (b == 0.0)
                    puts("Error: division by zero is not allowed.");
                else
                    printf("Result: %.2f\n", divide(a, b));
                break;

            case 5:
                status = read_two_integers(&x, &y);
                if (status == 0) {
                    puts("\nInput ended. Calculator closed.");
                    return 0;
                }
                if (status == -1) {
                    puts("Invalid input. Enter exactly two valid integers.");
                } else if (y == 0) {
                    puts("Error: modulus by zero is not allowed.");
                } else if (x == INT_MIN && y == -1) {
                    puts("Error: result is outside the range of int.");
                } else {
                    printf("Remainder: %d\n", modulus(x, y));
                }
                break;

            case 6:
                puts("Calculator closed. Thank you!");
                break;
        }
    } while (choice != 6);

    return 0;
}
