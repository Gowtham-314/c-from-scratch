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

#define MAX 500

// Dynamic stack for operators
typedef struct {
    char *data;
    int top;
    int capacity;
} Stack;

// Initialize stack
void initialize(Stack *s) {
    s->top = -1;
    s->capacity = 4;
    s->data = (char *)malloc(s->capacity * sizeof(char));
}

// Push operator into stack
void push(Stack *s, char ch) {
    if (s->top == s->capacity - 1) {
        int old = s->capacity;
        char *temp = (char *)realloc(
            s->data, s->capacity * 2 * sizeof(char));

        if (temp == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }

        s->data = temp;
        s->capacity = s->capacity * 2;

        printf("stack grew from %d to %d\n",
               old, s->capacity);
    }

    s->data[++s->top] = ch;
}

// Pop operator
char pop(Stack *s) {
    return s->data[s->top--];
}

// Return top element
char peek(Stack *s) {
    return s->data[s->top];
}

// isp: In-stack priority
int isp(char ch) {
    if (ch == '(')
        return 0;

    if (ch == '+' || ch == '-')
        return 1;

    if (ch == '*' || ch == '/' || ch == '%')
        return 2;

    return -1;
}

// icp: Incoming priority
int icp(char ch) {
    return isp(ch);
}

// Display operator stack
void displayStack(Stack *s) {
    int i;

    printf("Stack: ");

    if (s->top == -1)
        printf("EMPTY");

    for (i = 0; i <= s->top; i++)
        printf("%c ", s->data[i]);

    printf("\n");
}

// Convert infix to postfix
int infixToPostfix(char infix[], char postfix[]) {
    Stack s;
    int i, k = 0;
    int balance = 0;
    int expectOperand = 1;

    initialize(&s);

    for (i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isspace((unsigned char)ch))
            continue;

        if (isdigit((unsigned char)ch)) {
            if (!expectOperand) {
                printf("Invalid expression\n");
                free(s.data);
                return 0;
            }

            postfix[k++] = ch;
            postfix[k++] = ' ';
            expectOperand = 0;
        }

        else if (ch == '(') {
            if (!expectOperand) {
                printf("Invalid expression\n");
                free(s.data);
                return 0;
            }

            push(&s, ch);
            balance++;
        }

        else if (ch == ')') {
            if (balance == 0 || expectOperand) {
                printf("Unbalanced parentheses\n");
                free(s.data);
                return 0;
            }

            while (s.top != -1 && peek(&s) != '(') {
                postfix[k++] = pop(&s);
                postfix[k++] = ' ';
            }

            pop(&s);
            balance--;
            expectOperand = 0;
        }

        else if (ch == '+' || ch == '-' ||
                 ch == '*' || ch == '/' || ch == '%') {

            if (expectOperand) {
                printf("Invalid expression\n");
                free(s.data);
                return 0;
            }

            while (s.top != -1 &&
                   peek(&s) != '(' &&
                   isp(peek(&s)) >= icp(ch)) {

                postfix[k++] = pop(&s);
                postfix[k++] = ' ';
            }

            push(&s, ch);
            expectOperand = 1;
        }

        else {
            printf("Invalid character\n");
            free(s.data);
            return 0;
        }

        printf("Token: %c\n", ch);
        displayStack(&s);
    }

    if (balance != 0 || expectOperand) {
        printf("Unbalanced parentheses or invalid expression\n");
        free(s.data);
        return 0;
    }

    while (s.top != -1) {
        postfix[k++] = pop(&s);
        postfix[k++] = ' ';
    }

    postfix[k] = '\0';

    free(s.data);

    return 1;
}

// Evaluate postfix using second stack
int evaluatePostfix(char postfix[], int *answer) {
    int stack[MAX];
    int top = -1;
    char copy[MAX];
    char *token;

    strcpy(copy, postfix);

    token = strtok(copy, " ");

    while (token != NULL) {

        if (isdigit((unsigned char)token[0])) {
            stack[++top] = token[0] - '0';
        }

        else {
            int a, b, result;

            if (top < 1)
                return 0;

            b = stack[top--];
            a = stack[top--];

            switch (token[0]) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;

                case '/':
                    if (b == 0) {
                        printf("Division by zero\n");
                        return 0;
                    }
                    result = a / b;
                    break;

                case '%':
                    if (b == 0) {
                        printf("Division by zero\n");
                        return 0;
                    }
                    result = a % b;
                    break;

                default:
                    return 0;
            }

            stack[++top] = result;
        }

        printf("Token: %s\n", token);

        printf("Stack: ");
        for (int i = 0; i <= top; i++)
            printf("%d ", stack[i]);

        printf("\n");

        token = strtok(NULL, " ");
    }

    if (top != 0)
        return 0;

    *answer = stack[top];

    return 1;
}

// Convert infix to prefix (bonus)
void infixToPrefix(char infix[], char prefix[]) {
    char reverse[MAX], postfix[MAX];
    char copy[MAX];
    char *tokens[MAX];
    int i, k = 0, count = 0;

    int n = strlen(infix);

    // Reverse infix and interchange brackets
    for (i = n - 1; i >= 0; i--) {
        if (infix[i] == '(')
            reverse[k++] = ')';

        else if (infix[i] == ')')
            reverse[k++] = '(';

        else
            reverse[k++] = infix[i];
    }

    reverse[k] = '\0';

    // Convert reversed expression
    if (!infixToPostfixPrefix(reverse, postfix)) {
        strcpy(prefix, "Not available");
        return;
    }

    strcpy(copy, postfix);

    char *t = strtok(copy, " ");

    while (t != NULL) {
        tokens[count++] = t;
        t = strtok(NULL, " ");
    }

    prefix[0] = '\0';

    // Reverse postfix tokens to obtain prefix
    for (i = count - 1; i >= 0; i--) {
        strcat(prefix, tokens[i]);
        strcat(prefix, " ");
    }
}

// Helper for prefix conversion
int infixToPostfixPrefix(char infix[], char postfix[]) {
    Stack s;
    int i, k = 0;
    initialize(&s);

    for (i = 0; infix[i] != '\0'; i++) {
        char ch = infix[i];

        if (isspace((unsigned char)ch))
            continue;

        if (isdigit((unsigned char)ch)) {
            postfix[k++] = ch;
            postfix[k++] = ' ';
        }

        else if (ch == '(') {
            push(&s, ch);
        }

        else if (ch == ')') {
            while (s.top != -1 && peek(&s) != '(') {
                postfix[k++] = pop(&s);
                postfix[k++] = ' ';
            }

            if (s.top == -1) {
                free(s.data);
                return 0;
            }

            pop(&s);
        }

        else {
            while (s.top != -1 &&
                   peek(&s) != '(' &&
                   isp(peek(&s)) > icp(ch)) {

                postfix[k++] = pop(&s);
                postfix[k++] = ' ';
            }

            push(&s, ch);
        }
    }

    while (s.top != -1) {
        if (peek(&s) == '(') {
            free(s.data);
            return 0;
        }

        postfix[k++] = pop(&s);
        postfix[k++] = ' ';
    }

    postfix[k] = '\0';
    free(s.data);

    return 1;
}

// Main function
int main() {
    char infix[MAX];
    char postfix[MAX];
    char prefix[MAX];
    int result;

    printf("Enter infix expression: ");
    scanf("%499s", infix);

    printf("\n--- INFIX TO POSTFIX ---\n");

    if (infixToPostfix(infix, postfix)) {

        printf("\nPostfix Expression: %s\n", postfix);

        printf("\n--- POSTFIX EVALUATION ---\n");

        if (evaluatePostfix(postfix, &result))
            printf("\nResult = %d\n", result);
        else
            printf("\nInvalid postfix expression\n");

        printf("\n--- PREFIX EXPRESSION ---\n");

        infixToPrefix(infix, prefix);

        printf("Prefix: %s\n", prefix);
    }

    return 0;
}
