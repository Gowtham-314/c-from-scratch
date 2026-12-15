/*
    B1. Expression Evaluator : stack, dynamic array, Polish notation
    
    Write a program that:
    • Reads an infix expression with single-digit operands, the operators + - * / %, and ( ).
    • Checks that the parentheses are balanced.
    • Converts it to postfix using the isp/icp method, with the operator stack as a dynamic 
    array. Start with capacity 4 and double it with realloc when full.
    • Evaluates the postfix string with a second stack.
    • Prints the postfix form, the result, and the stack contents after every token for both the 
    conversion and the evaluation.
    • Reports "stack grew from 4 to 8" whenever a resize happens.

 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define INITIAL_CAPACITY 4

/* Dynamic character stack for conversion */
typedef struct
{
    char *data;
    int top;
    int capacity;
} CharStack;

/* Dynamic integer stack for evaluation */
typedef struct
{
    int *data;
    int top;
    int capacity;
} IntStack;

/* Initialize character stack */
void initCharStack(CharStack *s)
{
    s->data = malloc(INITIAL_CAPACITY * sizeof(char));

    if (s->data == NULL)
        exit(1);

    s->top = -1;
    s->capacity = INITIAL_CAPACITY;
}

/* Initialize integer stack */
void initIntStack(IntStack *s)
{
    s->data = malloc(INITIAL_CAPACITY * sizeof(int));

    if (s->data == NULL)
        exit(1);

    s->top = -1;
    s->capacity = INITIAL_CAPACITY;
}

/* Grow character stack */
void growCharStack(CharStack *s)
{
    int oldCapacity = s->capacity;
    int newCapacity = oldCapacity * 2;

    char *temp = realloc(s->data, newCapacity * sizeof(char));

    if (temp == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    s->data = temp;
    s->capacity = newCapacity;

    printf("Stack grew from %d to %d\n",
           oldCapacity, newCapacity);
}

/* Grow integer stack */
void growIntStack(IntStack *s)
{
    int oldCapacity = s->capacity;
    int newCapacity = oldCapacity * 2;

    int *temp = realloc(s->data, newCapacity * sizeof(int));

    if (temp == NULL)
    {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    s->data = temp;
    s->capacity = newCapacity;

    printf("Stack grew from %d to %d\n",
           oldCapacity, newCapacity);
}

/* Push character */
void pushChar(CharStack *s, char value)
{
    if (s->top == s->capacity - 1)
        growCharStack(s);

    s->data[++s->top] = value;
}

/* Pop character */
char popChar(CharStack *s)
{
    return s->data[s->top--];
}

/* Push integer */
void pushInt(IntStack *s, int value)
{
    if (s->top == s->capacity - 1)
        growIntStack(s);

    s->data[++s->top] = value;
}

/* Pop integer */
int popInt(IntStack *s)
{
    return s->data[s->top--];
}

/* Print character stack */
void printCharStack(CharStack *s)
{
    int i;

    if (s->top == -1)
    {
        printf("Empty");
        return;
    }

    for (i = 0; i <= s->top; i++)
        printf("%c ", s->data[i]);
}

/* Print integer stack */
void printIntStack(IntStack *s)
{
    int i;

    if (s->top == -1)
    {
        printf("Empty");
        return;
    }

    for (i = 0; i <= s->top; i++)
        printf("%d ", s->data[i]);
}

/* Operator precedence */
int precedence(char op)
{
    if (op == '+' || op == '-')
        return 1;

    if (op == '*' || op == '/' || op == '%')
        return 2;

    return 0;
}

/* Check whether character is an operator */
int isOperator(char ch)
{
    return ch == '+' || ch == '-' ||
           ch == '*' || ch == '/' || ch == '%';
}

/* Display conversion trace */
void conversionRow(char token, CharStack *s)
{
    printf("%-12c", token);
    printCharStack(s);
    printf("\n");
}

/* Infix to postfix conversion */
int infixToPostfix(char infix[], char postfix[])
{
    CharStack s;
    int i, j = 0;
    int balance = 0;

    initCharStack(&s);

    printf("\nINFIX TO POSTFIX CONVERSION\n");
    printf("-----------------------------------\n");
    printf("%-12s%s\n", "Token", "Stack (bottom to top)");
    printf("-----------------------------------\n");

    for (i = 0; infix[i] != '\0'; i++)
    {
        char ch = infix[i];

        if (isspace((unsigned char)ch))
            continue;

        if (isdigit((unsigned char)ch))
        {
            postfix[j++] = ch;
            postfix[j++] = ' ';
        }
        else if (ch == '(')
        {
            pushChar(&s, ch);
            balance++;
        }
        else if (ch == ')')
        {
            balance--;

            if (balance < 0)
            {
                printf("%-12cInvalid parentheses\n", ch);
                free(s.data);
                return 0;
            }

            while (s.top != -1 && s.data[s.top] != '(')
            {
                postfix[j++] = popChar(&s);
                postfix[j++] = ' ';
            }

            if (s.top != -1)
                popChar(&s);
        }
        else if (isOperator(ch))
        {
            while (s.top != -1 &&
                   s.data[s.top] != '(' &&
                   precedence(s.data[s.top]) >= precedence(ch))
            {
                postfix[j++] = popChar(&s);
                postfix[j++] = ' ';
            }

            pushChar(&s, ch);
        }
        else
        {
            printf("\nInvalid character: %c\n", ch);
            free(s.data);
            return 0;
        }

        conversionRow(ch, &s);
    }

    if (balance != 0)
    {
        printf("\nUnbalanced parentheses!\n");
        free(s.data);
        return 0;
    }

    while (s.top != -1)
    {
        char op = popChar(&s);

        if (op == '(')
        {
            printf("\nUnbalanced parentheses!\n");
            free(s.data);
            return 0;
        }

        postfix[j++] = op;
        postfix[j++] = ' ';
    }

    postfix[j] = '\0';

    printf("%-12s", "END");
    printCharStack(&s);
    printf("\n");

    free(s.data);

    return 1;
}

/* Apply an operator */
int calculate(int a, int b, char op)
{
    switch (op)
    {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;

        case '/':
            if (b == 0)
            {
                printf("\nDivision by zero!\n");
                exit(1);
            }
            return a / b;

        case '%':
            if (b == 0)
            {
                printf("\nModulo by zero!\n");
                exit(1);
            }
            return a % b;
    }

    return 0;
}

/* Postfix evaluation */
int evaluatePostfix(char postfix[])
{
    IntStack s;
    char copy[300];
    char *token;
    int a, b, result;

    initIntStack(&s);

    printf("\nPOSTFIX EVALUATION\n");
    printf("-----------------------------------\n");
    printf("%-12s%s\n", "Token", "Stack (bottom to top)");
    printf("-----------------------------------\n");

    strcpy(copy, postfix);
    token = strtok(copy, " ");

    while (token != NULL)
    {
        if (isdigit((unsigned char)token[0]))
        {
            pushInt(&s, token[0] - '0');
        }
        else if (isOperator(token[0]))
        {
            if (s.top < 1)
            {
                printf("\nInvalid postfix expression!\n");
                free(s.data);
                exit(1);
            }

            b = popInt(&s);
            a = popInt(&s);

            result = calculate(a, b, token[0]);
            pushInt(&s, result);
        }

        printf("%-12s", token);
        printIntStack(&s);
        printf("\n");

        token = strtok(NULL, " ");
    }

    if (s.top != 0)
    {
        printf("\nInvalid postfix expression!\n");
        free(s.data);
        exit(1);
    }

    result = popInt(&s);
    free(s.data);

    return result;
}

int postfixToPrefix(const char postfix[], char prefix[])
{
    char copy[300];
    char stack[100][300];
    char combined[300];
    char *token;
    int top = -1;

    strcpy(copy, postfix);
    token = strtok(copy, " ");

    while (token != NULL)
    {
        if (isdigit((unsigned char)token[0]) && token[1] == '\0')
        {
            if (top + 1 >= 100)
                return 0;

            stack[++top][0] = token[0];
            stack[top][1] = '\0';
        }
        else if (isOperator(token[0]) && token[1] == '\0')
        {
            int length;

            if (top < 1)
                return 0;

            length = snprintf(
                combined,
                sizeof(combined),
                "%c %s %s",
                token[0],
                stack[top - 1],
                stack[top]
            );
            if (length < 0 || (size_t)length >= sizeof(combined))
                return 0;

            top -= 2;
            strcpy(stack[++top], combined);
        }
        else
        {
            return 0;
        }

        token = strtok(NULL, " ");
    }

    if (top != 0)
        return 0;

    strcpy(prefix, stack[0]);
    return 1;
}

/* Main function */
int main()
{
    char infix[100];
    char postfix[300];
    char prefix[300];
    int result;

    printf("Enter infix expression: ");
    fgets(infix, sizeof(infix), stdin);

    if (!infixToPostfix(infix, postfix))
    {
        printf("Expression rejected.\n");
        return 1;
    }

    printf("\nPostfix Expression: %s\n", postfix);
    if (postfixToPrefix(postfix, prefix))
        printf("Prefix Expression: %s\n", prefix);
    else
        printf("Unable to generate prefix expression.\n");

    result = evaluatePostfix(postfix);

    printf("\nFinal Result = %d\n", result);

    return 0;
}
