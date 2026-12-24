# Menu-Driven Calculator in C

A console-based calculator developed in **C (C11)** for a programming mini-project. It demonstrates arithmetic operators, functions, `switch-case`, input/output, and repetition using a loop.

## Features
- Addition, subtraction, multiplication, and division using decimal numbers.
- Modulus using integer operands.
- Repeats the menu until the user selects **Exit**.
- Handles invalid menu selections and prevents division/modulus by zero.
- Uses small functions to keep the implementation readable.

## Project structure
```text
menu-driven-calculator/
├── README.md
├── .gitignore
├── LICENSE
├── src/calculator.c
└── screenshots/
    ├── calculator-demo.svg
    └── calculator-error-handling.svg
```

## Requirements
- GCC or another C11-compatible compiler.
- Windows, Linux, or macOS terminal.

## Compile and run

Linux / macOS:
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic src/calculator.c -o calculator
./calculator
```

Windows (MinGW-w64):
```bash
gcc -std=c11 -Wall -Wextra -Wpedantic src/calculator.c -o calculator.exe
calculator.exe
```

## Example session
```text
========== MENU-DRIVEN CALCULATOR ==========
1. Addition       (+)
2. Subtraction    (-)
3. Multiplication (*)
4. Division      (/)
5. Modulus       (%)
6. Exit
============================================
Enter your choice (1-6): 1
Enter two numbers: 12.5 7.5
Result: 20.00
```

## Academic note
This is an educational mini-project. The modulus operation accepts integers because C's `%` operator is defined for integer operands. The program reports invalid numeric input and exits safely.

## License
Released under the MIT License. See [LICENSE](LICENSE).
