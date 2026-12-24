#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *data;
    int top, capacity;
} CharStack;

typedef struct {
    int *data;
    int top, capacity;
} IntStack;

void initChar(CharStack *s) {
    s->capacity = 4; s->top = -1;
    s->data = (char *)malloc(s->capacity * sizeof(char));
}
void pushChar(CharStack *s, char x) {
    if (s->top + 1 == s->capacity) {
        int old = s->capacity;
        char *p = (char *)realloc(s->data, s->capacity * 2 * sizeof(char));
        if (!p) { printf("Memory allocation failed.\n"); exit(1); }
        s->data = p; s->capacity *= 2;
        printf("stack grew from %d to %d\n", old, s->capacity);
    }
    s->data[++s->top] = x;
}
char popChar(CharStack *s) { return s->data[s->top--]; }
char peekChar(CharStack *s) { return s->data[s->top]; }
void showChar(CharStack *s) {
    int i;
    printf("Operator stack: ");
    for (i = 0; i <= s->top; i++) printf("%c ", s->data[i]);
    printf("\n");
}
void initInt(IntStack *s) {
    s->capacity = 4; s->top = -1;
    s->data = (int *)malloc(s->capacity * sizeof(int));
}
void pushInt(IntStack *s, int x) {
    if (s->top + 1 == s->capacity) {
        int old = s->capacity;
        int *p = (int *)realloc(s->data, s->capacity * 2 * sizeof(int));
        if (!p) { printf("Memory allocation failed.\n"); exit(1); }
        s->data = p; s->capacity *= 2;
        printf("stack grew from %d to %d\n", old, s->capacity);
    }
    s->data[++s->top] = x;
}
int popInt(IntStack *s) { return s->data[s->top--]; }
void showInt(IntStack *s) {
    int i;
    printf("Value stack: ");
    for (i = 0; i <= s->top; i++) printf("%d ", s->data[i]);
    printf("\n");
}
int isp(char op) {
    switch (op) {
        case '+': case '-': return 2;
        case '*': case '/': case '%': return 4;
        case '(': return 0;
        default: return -1;
    }
}
int icp(char op) {
    switch (op) {
        case '+': case '-': return 1;
        case '*': case '/': case '%': return 3;
        case '(': return 5;
        default: return -1;
    }
}
int apply(int a, int b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': if (b == 0) { printf("Division by zero.\n"); exit(1); } return a / b;
        case '%': if (b == 0) { printf("Division by zero.\n"); exit(1); } return a % b;
    }
    return 0;
}
int main(void) {
    char infix[256], postfix[512] = "";
    CharStack ops;
    IntStack values;
    int i, balanced = 0, expectOperand = 1;

    printf("Enter infix expression (single-digit operands): ");
    if (!fgets(infix, sizeof(infix), stdin)) return 0;
    initChar(&ops);

    for (i = 0; infix[i] != '\0'; i++) {
        char c = infix[i];
        if (isspace((unsigned char)c)) continue;

        if (isdigit((unsigned char)c)) {
            if (!expectOperand) { printf("Invalid expression.\n"); return 1; }
            {
                char term[4];
                term[0] = c; term[1] = ' '; term[2] = '\0';
                strcat(postfix, term);
            }
            expectOperand = 0;
        } else if (c == '(') {
            if (!expectOperand) { printf("Invalid expression.\n"); return 1; }
            pushChar(&ops, c);
        } else if (c == ')') {
            if (expectOperand) { printf("Invalid expression.\n"); return 1; }
            while (ops.top >= 0 && peekChar(&ops) != '(') {
                char term[4] = { popChar(&ops), ' ', '\0' };
                strcat(postfix, term);
            }
            if (ops.top < 0) { printf("Unbalanced parentheses.\n"); free(ops.data); return 1; }
            popChar(&ops);
            expectOperand = 0;
        } else if (isp(c) >= 0) {
            if (expectOperand) { printf("Invalid expression.\n"); return 1; }
            while (ops.top >= 0 && isp(peekChar(&ops)) >= icp(c)) {
                char term[4] = { popChar(&ops), ' ', '\0' };
                strcat(postfix, term);
            }
            pushChar(&ops, c);
            expectOperand = 1;
        } else {
            printf("Invalid character: %c\n", c); free(ops.data); return 1;
        }
        printf("Read token: %c | Postfix: %s", c, postfix);
        showChar(&ops);
    }
    if (expectOperand) { printf("Invalid or incomplete expression.\n"); free(ops.data); return 1; }
    while (ops.top >= 0) {
        char op = popChar(&ops);
        if (op == '(') { balanced = 1; break; }
        {
            char term[4] = { op, ' ', '\0' };
            strcat(postfix, term);
        }
    }
    if (balanced) { printf("Unbalanced parentheses.\n"); free(ops.data); return 1; }
    free(ops.data);

    printf("\nPostfix: %s\n", postfix);
    initInt(&values);
    for (i = 0; postfix[i] != '\0'; i++) {
        char c = postfix[i];
        if (isspace((unsigned char)c)) continue;
        if (isdigit((unsigned char)c)) pushInt(&values, c - '0');
        else {
            int b, a;
            if (values.top < 1) { printf("Invalid postfix expression.\n"); free(values.data); return 1; }
            b = popInt(&values); a = popInt(&values);
            pushInt(&values, apply(a, b, c));
        }
        printf("Evaluated token: %c | ", c);
        showInt(&values);
    }
    if (values.top != 0) printf("Invalid postfix expression.\n");
    else printf("Result: %d\n", popInt(&values));
    free(values.data);
    return 0;
}
