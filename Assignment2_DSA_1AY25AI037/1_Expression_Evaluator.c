/* B1: Expression Evaluator using stack and dynamic array
   Supports single digit operands, + - * / %, and parentheses. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *a;
    int top, capacity;
} CharStack;

typedef struct {
    int *a;
    int top, capacity;
} IntStack;

void initChar(CharStack *s) {
    s->capacity = 4; s->top = -1;
    s->a = (char *)malloc(s->capacity * sizeof(char));
}
void pushChar(CharStack *s, char x) {
    if (s->top + 1 == s->capacity) {
        int old = s->capacity;
        char *temp = (char *)realloc(s->a, old * 2 * sizeof(char));
        if (temp == NULL) { printf("Memory allocation failed.\n"); exit(1); }
        s->a = temp; s->capacity *= 2;
        printf("stack grew from %d to %d\n", old, s->capacity);
    }
    s->a[++s->top] = x;
}
char popChar(CharStack *s) { return s->a[s->top--]; }
char peekChar(CharStack *s) { return s->a[s->top]; }

void initInt(IntStack *s) {
    s->capacity = 4; s->top = -1;
    s->a = (int *)malloc(s->capacity * sizeof(int));
}
void pushInt(IntStack *s, int x) {
    if (s->top + 1 == s->capacity) {
        int *temp = (int *)realloc(s->a, s->capacity * 2 * sizeof(int));
        if (temp == NULL) { printf("Memory allocation failed.\n"); exit(1); }
        s->a = temp; s->capacity *= 2;
    }
    s->a[++s->top] = x;
}
int popInt(IntStack *s) { return s->a[s->top--]; }

int isp(char op) {
    if (op == '(') return 0;
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/' || op == '%') return 2;
    return -1;
}
int icp(char op) { return isp(op); }

void showCharStack(CharStack *s) {
    int i;
    printf("Stack: ");
    if (s->top == -1) printf("EMPTY");
    for (i = 0; i <= s->top; i++) printf("%c ", s->a[i]);
    printf("\n");
}
void showIntStack(IntStack *s) {
    int i;
    printf("Stack: ");
    if (s->top == -1) printf("EMPTY");
    for (i = 0; i <= s->top; i++) printf("%d ", s->a[i]);
    printf("\n");
}

int precedence(char op) { return isp(op); }

int convert(char infix[], char postfix[]) {
    CharStack s; int i, k = 0, expectOperand = 1, balance = 0;
    initChar(&s);
    for (i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if (isspace((unsigned char)c)) continue;
        if (isdigit((unsigned char)c)) {
            if (!expectOperand) { printf("Invalid expression.\n"); free(s.a); return 0; }
            postfix[k++] = c; postfix[k++] = ' '; expectOperand = 0;
        } else if (c == '(') {
            if (!expectOperand) { printf("Invalid expression.\n"); free(s.a); return 0; }
            pushChar(&s, c); balance++;
        } else if (c == ')') {
            if (expectOperand || balance == 0) { printf("Invalid parentheses/expression.\n"); free(s.a); return 0; }
            while (s.top != -1 && peekChar(&s) != '(') {
                postfix[k++] = popChar(&s); postfix[k++] = ' ';
            }
            if (s.top == -1) { printf("Unbalanced parentheses.\n"); free(s.a); return 0; }
            popChar(&s); balance--; expectOperand = 0;
        } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%') {
            if (expectOperand) { printf("Invalid expression.\n"); free(s.a); return 0; }
            while (s.top != -1 && peekChar(&s) != '(' &&
                   isp(peekChar(&s)) >= icp(c)) {
                postfix[k++] = popChar(&s); postfix[k++] = ' ';
            }
            pushChar(&s, c); expectOperand = 1;
        } else { printf("Invalid character: %c\n", c); free(s.a); return 0; }
        printf("Read token: %c\n", c); showCharStack(&s);
    }
    if (balance != 0 || expectOperand) {
        printf("Unbalanced parentheses or incomplete expression.\n");
        free(s.a); return 0;
    }
    while (s.top != -1) {
        char c = popChar(&s);
        if (c == '(') { printf("Unbalanced parentheses.\n"); free(s.a); return 0; }
        postfix[k++] = c; postfix[k++] = ' ';
    }
    postfix[k] = '\0';
    free(s.a);
    return 1;
}

int evaluate(char postfix[]) {
    IntStack s; char copy[500], *token;
    initInt(&s);
    strcpy(copy, postfix);
    token = strtok(copy, " ");
    while (token != NULL) {
        if (isdigit((unsigned char)token[0]) && token[1] == '\0') {
            pushInt(&s, token[0] - '0');
        } else {
            int b, a, result;
            if (s.top < 1) { printf("Invalid postfix expression.\n"); free(s.a); return 0; }
            b = popInt(&s); a = popInt(&s);
            if ((token[0] == '/' || token[0] == '%') && b == 0) {
                printf("Division by zero is not allowed.\n"); free(s.a); return 0;
            }
            switch (token[0]) {
                case '+': result = a + b; break;
                case '-': result = a - b; break;
                case '*': result = a * b; break;
                case '/': result = a / b; break;
                case '%': result = a % b; break;
                default: printf("Invalid operator.\n"); free(s.a); return 0;
            }
            pushInt(&s, result);
        }
        printf("Token: %s\n", token); showIntStack(&s);
        token = strtok(NULL, " ");
    }
    if (s.top != 0) { printf("Invalid expression.\n"); free(s.a); return 0; }
    {
        int answer = popInt(&s);
        free(s.a);
        return answer;
    }
}

/* Bonus: make prefix by reversing infix, swapping brackets, then converting. */
void makePrefix(char infix[], char prefix[]) {
    char rev[500], post[1000]; int n = strlen(infix), i, k = 0;
    for (i = n - 1; i >= 0; i--) {
        if (infix[i] == '(') rev[k++] = ')';
        else if (infix[i] == ')') rev[k++] = '(';
        else rev[k++] = infix[i];
    }
    rev[k] = '\0';
    if (!convert(rev, post)) { strcpy(prefix, "Not available"); return; }
    /* Reverse the space-separated postfix tokens. */
    {
        char *tokens[500], copy[1000]; int count = 0;
        strcpy(copy, post);
        char *t = strtok(copy, " ");
        while (t && count < 500) { tokens[count++] = t; t = strtok(NULL, " "); }
        prefix[0] = '\0';
        for (i = count - 1; i >= 0; i--) {
            strcat(prefix, tokens[i]); strcat(prefix, " ");
        }
    }
}

int main(void) {
    char infix[500], postfix[1000], prefix[1000];
    printf("Enter infix expression: ");
    if (scanf("%499s", infix) != 1) return 0;
    if (convert(infix, postfix)) {
        int result;
        printf("\nPostfix: %s\n", postfix);
        result = evaluate(postfix);
        printf("Result: %d\n", result);
        printf("\nPrefix (bonus): ");
        makePrefix(infix, prefix);
        printf("%s\n", prefix);
    }
    return 0;
}
