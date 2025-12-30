#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

#define SIZE 50

typedef struct {
    float arr[SIZE];
    int top;
} STACK;

void push(STACK *s, float c) {
    s->arr[++s->top] = c;
}

float pop(STACK *s) {
    if (s->top == -1) {
        printf("Invalid expression\n");
        exit(0);
    }
    return s->arr[s->top--];
}

float operate(float a, float b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        case '^': return pow(a, b);
        default:
            printf("Invalid operator\n");
            exit(0);
    }
}

float evalPref(char pref[]) {
    STACK s;
    int i;
    char symbol;
    float a, b;
    s.top = -1;

    for (i = strlen(pref) - 1; i >= 0; i--) {
        symbol = pref[i];

        if (isalpha(symbol)) {
            printf("Invalid expression\n");
            exit(0);
        }

        if (isdigit(symbol)) {
            push(&s, symbol - '0');
        }
        else { //Not enough Operands Invalid
            if (s.top < 1) {
                printf("Invalid expression\n");
                exit(0);
            }

            a = pop(&s);
            b = pop(&s);
            push(&s, operate(a, b, symbol));
        }
    }
// Final stack has only 1 Val
    if (s.top != 0) {
        printf("Invalid expression\n");
        exit(0);
    }	
    return pop(&s);
}

int main() {
    char pref[SIZE];
    float result;
    printf("Enter pref expr : ");
    scanf("%s", pref);
    result = evalPref(pref);
    printf("%d\n", (int)result);
    return 0;
}

