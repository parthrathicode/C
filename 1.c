#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#define SIZE 50
struct stack {
    int top;
    char data[SIZE];
};
typedef struct stack STACK;

void push(STACK *s, char item) {
    if (s->top == SIZE - 1) {
        printf("Stack overflow\n");
        exit(1);
    }
    s->data[++(s->top)] = item;
}

char pop(STACK *s) {
    if (s->top == -1) {
        printf("Stack underflow\n");
        exit(1);
    }
    return s->data[(s->top)--];
}

int precedence(char symbol) {
    switch (symbol) {
        case '+':
        case '-': return 1;
        case '*':
        case '/': return 2;
        case '^': return 3;
        default : return 0;
    }
}

int isOperator(char ch) {
    if (ch == '+' || ch == '-' || ch == '*' || ch == '/' || ch == '^')
        return 1;
    return 0;
}

void infixToPostfix(STACK *s, char infix[], char postfix[]) {
    int i = 0, j = 0;
    char symbol, temp;
    while ((symbol = infix[i++]) != '\0') {
        /* Operand */
        if (isalnum(symbol)) {
            postfix[j++] = symbol;
        }
        else if (symbol == '(') {
            push(s, symbol);
        }
        else if (symbol == ')') {
            while (s->top != -1 && s->data[s->top] != '(')
                postfix[j++] = pop(s);

            if (s->top == -1) {
                printf("Invalid expression\n");
                exit(1);
            }
            pop(s); 
        }

        else if (isOperator(symbol)) {
            while (s->top != -1 &&
                   precedence(s->data[s->top]) >= precedence(symbol)) {
                postfix[j++] = pop(s);
            }
            push(s, symbol);
        }

        else {
            printf("Invalid character in expression\n");
            exit(1);
        }
    }

    /* Pop remaining operators */
    while (s->top != -1) {
        if (s->data[s->top] == '(') {
            printf("Invalid expression\n");
            exit(1);
        }
        postfix[j++] = pop(s);
    }
    postfix[j] = '\0';
}

int main() {
    STACK s;
    char infix[SIZE], postfix[SIZE];
    s.top = -1;
    printf("Enter infix expression: ");
    scanf("%s", infix);
    infixToPostfix(&s, infix, postfix);
    printf("Postfix expression: %s\n", postfix);
    return 0;
}

