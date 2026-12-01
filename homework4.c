#include <stdio.h>

/*
 * Practice 4: Operators and Control Structures
 * Student Name: Itai Tillman
 * Student I.D: 221374085
 * Instructions: Complete the TODO sections in each exercise function.
 */

/* Menu options */
#define MENU_CALCULATOR           1
#define MENU_FIBONACCI            2
#define MENU_MULTIPLICATION_TABLE 3
#define MENU_ID_CHECK             4
#define MENU_DIGITS_SUM           5
#define MENU_NUMBERS_LIST         6
#define MENU_SEVEN_BOOM           7
#define MENU_EXIT                 8

/* Exercise constants */
#define INPUT_SIZE                256
#define FIBONACCI_MAX_INDEX       93
#define ID_DIGITS_COUNT           8
#define MULTIPLICATION_TABLE_SIZE 10
#define SEVEN_BOOM_LIMIT          100

/* Function declarations */
void printMenu(void);
void runCalculator(void);
void printFibonacci(void);
void printMultiplicationTable(void);
void checkIdDigit(void);
void calculateDigitsSum(void);
void processNumbersList(void);
void playSevenBoom(void);

/* Helper declarations */
static void clearInputBuffer(void);
// you may add more helpers...

int main(void)
{
    int choice = 0;
    do
    {
        printMenu();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Please enter a number.\n");

            /* Clear the invalid input so the next scanf can read. */
            int character;
            while ((character = getchar()) != '\n' && character != EOF)
            {
                /* Discard remaining characters on this line. */
            }

            choice = 0;
            continue;
        }

        switch (choice)
        {
            case MENU_CALCULATOR:
                runCalculator();
                break;

            case MENU_FIBONACCI:
                printFibonacci();
                break;

            case MENU_MULTIPLICATION_TABLE:
                printMultiplicationTable();
                break;

            case MENU_ID_CHECK:
                checkIdDigit();
                break;

            case MENU_DIGITS_SUM:
                calculateDigitsSum();
                break;

            case MENU_NUMBERS_LIST:
                processNumbersList();
                break;

            case MENU_SEVEN_BOOM:
                playSevenBoom();
                break;

            case MENU_EXIT:
                printf("Exiting the program\n");
                break;

            default:
                printf("Invalid choice. Please select an option from the menu.\n");
                break;
        }

        printf("\n");

    } while (choice != MENU_EXIT);

    return 0;
}

/*
 * Prints the available menu options.
 */
void printMenu(void)
{
    printf("========== MENU ==========\n");
    printf("%d. Calculator\n", MENU_CALCULATOR);
    printf("%d. Fibonacci\n", MENU_FIBONACCI);
    printf("%d. Multiplication table\n", MENU_MULTIPLICATION_TABLE);
    printf("%d. ID check\n", MENU_ID_CHECK);
    printf("%d. Digits sum\n", MENU_DIGITS_SUM);
    printf("%d. Numbers list\n", MENU_NUMBERS_LIST);
    printf("%d. Seven Boom\n", MENU_SEVEN_BOOM);
    printf("%d. Exit\n", MENU_EXIT);
    printf("==========================\n");
}

/*
 * Clears remaining characters from stdin up to the next newline or EOF.
 */
static void clearInputBuffer(void)
{
    int character;
    while ((character = getchar()) != '\n' && character != EOF)
    {
        /* Discard remaining characters on this line. */
    }
}

/*
 * Exercise 1: Calculator
 * Ask for two numbers and an operator (+, -, *, /), then print the result.
 */
void runCalculator(void)
{
    double calcNum1, calcNum2, calcResult;
    char calcOperator;

    printf("Enter first number: ");
    scanf(" %lf", &calcNum1);

    printf("Enter an operator (+, -, *, /): ");
    scanf(" %c", &calcOperator);

    printf("Enter second number: ");
    scanf(" %lf", &calcNum2);

    switch (calcOperator) {
        case '+':
            calcResult = calcNum1 + calcNum2;
            break;
        case '-':
            calcResult = calcNum1 - calcNum2;
            break;
        case '*':
            calcResult = calcNum1 * calcNum2;
            break;
        case '/':
            if (calcNum2 == 0) {
                printf("Error: Division by zero is not allowed.\n");
                return;
            }
            calcResult = calcNum1 / calcNum2;
            break;
        default:
        printf("Error: Invalid operator '%c'. Supported operators are +, -, *, /.\n", calcOperator); 
        return;
    }
    printf("Result: %.2lf\n", calcResult);

}

/*
 * Exercise 2: Fibonacci
 * Ask for a non-negative index and print the Fibonacci number at that index.
 * The sequence starts with F(0) = 0 and F(1) = 1.
 */
void printFibonacci(void)
{
    unsigned long fibonacciInput, fibonacciNumber, fibonacciLastNumber, fibonacciLastLastNumber;
    printf("Enter a non-negative index (0-%d): ", FIBONACCI_MAX_INDEX);
    scanf("%lu", &fibonacciInput);
    if (fibonacciInput > FIBONACCI_MAX_INDEX) {
        printf("Error: Index must be between 0 and %d inclusive.", FIBONACCI_MAX_INDEX);
        return;
    }
    fibonacciNumber = 1;
    fibonacciLastNumber = 1;
    fibonacciLastLastNumber = 0;
    for (unsigned i = 1; i < fibonacciInput; i++) {
        fibonacciNumber = fibonacciLastNumber+ fibonacciLastLastNumber;
        fibonacciLastLastNumber = fibonacciLastNumber;
        fibonacciLastNumber = fibonacciNumber;
    }
    if (fibonacciInput == 0) {fibonacciNumber = 0;}
    printf("F(%lu) = %lu", fibonacciInput, fibonacciNumber);
}

/*
 * Exercise 3: Multiplication table
 * Print the multiplication table.
 */
void printMultiplicationTable(void)
{
    printf("\n    |");

    for (int i = 1; i <=MULTIPLICATION_TABLE_SIZE; i++) 
    {
        printf("%4d", i);
    }

    printf("\n\n----+");

    for (int i = 1; i <=MULTIPLICATION_TABLE_SIZE; i++) 
    {
        printf("----");
    }
    
    for (int i = 1; i <=MULTIPLICATION_TABLE_SIZE; i++) {
        printf("\n\n%3d | ", i);
        for (int j = 1; j <=MULTIPLICATION_TABLE_SIZE; j++) {
            printf("%3d ", i*j);
        }
    }
}

/*
 * Exercise 4: ID check digit
 * Read the first ID_DIGITS_COUNT digits and calculate the check digit.
 * Every second digit is multiplied by 2; if the result has two digits,
 * add those digits together. Add the resulting digits and calculate
 * the difference to the next multiple of 10.
 */
void checkIdDigit(void)
{
    char idDigits[ID_DIGITS_COUNT];
    int idTotal = 0, idCheckDigit;
    printf("Enter the first %d digits of the ID: ", ID_DIGITS_COUNT);
    scanf("%8s", idDigits);
    for (int i = 0; i < ID_DIGITS_COUNT; i++) 
    {
        if (!((idDigits[i] >= 48) && (idDigits[i] <= 57))) {
            printf("Error: Input must contain only decimal digits (0-9).");
            return;
        }
        idDigits[i] = idDigits[i] - '0';
    }

    for (int i = 0; i < ID_DIGITS_COUNT; i++) {
        if ((i + 1) % 2 == 0) 
        {
            if ((idDigits[i] * 2) >= 10) {
                idTotal += (idDigits[i]*2 % 10) + (idDigits[i]*2 / 10);
            }
            else {
                idTotal += idDigits[i] * 2;
            }
        }
        else {
            idTotal += idDigits[i];
        }
    }

    idCheckDigit = (10 - (idTotal % 10)) % 10;
    printf("Check digit: %d", idCheckDigit);

}

/*
 * Exercise 5: Final digit sum
 * Repeatedly sum the digits until only one digit remains.
 */
void calculateDigitsSum(void)
{
    int digitSumNum, digitSumTotal = 0;
    
    printf("Enter a non-negative integer: ");
    scanf("%d", &digitSumNum);
    if (digitSumNum < 0) {
        printf("Error: Number must be non-negative.");
        return;
    }
    
    do {
        digitSumTotal = 0;

        while (digitSumNum > 0) {
            digitSumTotal += digitSumNum % 10;
            digitSumNum /= 10;
        }

        digitSumNum = digitSumTotal;

    } while (digitSumTotal > 9);

    printf("Final digit sum: %d", digitSumTotal);
}

/*
 * Exercise 6: Numbers list
 * Read positive integers until a non-positive number is entered.
 * Skip multiples of 5. Then print the sum, average, and largest accepted
 * number, as requested in the exercise sheet.
 */
void processNumbersList(void)
{
    int proccessNumsInput = 1, proccessNumsSum = 0, proccessNumsCount = 0, proccessNumsLargest = 0;
    double proccessNumsAverage;

    printf("Enter positive integers (enter 0 or a negative number to stop): \n");


    while (proccessNumsInput > 0)
    {
        scanf(" %d", &proccessNumsInput);
        if (proccessNumsInput <= 0) {break;}

        if ((proccessNumsInput % 5) == 0) {continue;}
        proccessNumsSum = proccessNumsInput + proccessNumsSum;
        proccessNumsCount++;
        if (proccessNumsInput > proccessNumsLargest) {
            proccessNumsLargest = proccessNumsInput;
        }


    }
    if (proccessNumsCount > 0) {
    proccessNumsAverage = (double) proccessNumsSum / proccessNumsCount;

    printf("Sum: %d\n", proccessNumsSum);
    printf("Average: %.2lf\n", proccessNumsAverage);
    printf("Largest: %d\n", proccessNumsLargest);
    }
    else {
        printf("No valid numbers were accepted. Sum, average, and maximum are unavailable.");
    }

}

/*
 * Exercise 7: Seven Boom
 * Play from 1 through SEVEN_BOOM_LIMIT.
 * Replace numbers that are multiples of 7 or contain the digit 7 with "b".
 * The player loses after an invalid answer and wins by reaching the limit.
 */
void playSevenBoom(void)
{
    int sevenBoomUserInput, sevenBoomNumContainsSeven;
    char sevenBoomUserInputChar;

    printf("Starting Seven Boom from 1 to %d!\n", SEVEN_BOOM_LIMIT);
    for (int i = 1; i <= SEVEN_BOOM_LIMIT; i++) {
        sevenBoomNumContainsSeven = 0;

        if (((i % 10) == 7) || (((i/10) % 10) == 7) || ((i % 7) == 0)) {
            sevenBoomNumContainsSeven = 1;
        } 


        if (i % 2) {
            printf("\n\nYour turn: ");
            scanf("%d", &sevenBoomUserInput);
            if ((sevenBoomUserInput != i) && !sevenBoomNumContainsSeven) {
                printf("\nWrong! Expected '%d'. You lose. haha!", i);
                return;
            }
            if (sevenBoomNumContainsSeven) {
                scanf("%c", &sevenBoomUserInputChar);
                if (sevenBoomUserInputChar != 'b') {
                    printf("\nWrong! Expected 'b'. You lose. haha!");
                    return;
                }
            }
        } 
        else {
            if (sevenBoomNumContainsSeven) {
                printf("\nComputer: b");
            }
            else {
                printf("\nComputer: %d", i);
            }
        }
    }
    printf("Congratulations! You reached %d and won Seven Boom! You are worthy of my special method!\n", SEVEN_BOOM_LIMIT);
    clearInputBuffer();
}
