#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

int precedence(char c) {
    if(c == '^')
        return 3;
    else if(c == '*' || c == '/' || c == '%')
        return 2;
    else if(c == '+' || c == '-')
        return 1;
    else
        return -1;
}

char Associativity(char c) {
    if(c == '^')
        return 'R';
    else
        return 'L';
}

void infixpostfix(char infix[], char postfix[]) {
    char stack[100];
    int top = -1, in = 0;

    for(int i = 0; i < strlen(infix); i++) {
        char c = infix[i];

        if(isalnum(c)) {
            postfix[in++] = c;
        }
        else if(c == '(') {
            stack[++top] = c;
        }
        else if(c == ')') {
            while(top > -1 && stack[top] != '(') {
                postfix[in++] = stack[top--];
            }
            top--;
        }
        else {
            while(top > -1 && stack[top] != '(' &&
                 (precedence(stack[top]) > precedence(c) ||
                 (precedence(stack[top]) == precedence(c) &&
                 Associativity(c) == 'L'))) {

                postfix[in++] = stack[top--];
            }

            stack[++top] = c;
        }
    }

    while(top > -1) {
        postfix[in++] = stack[top--];
    }

    postfix[in] = '\0';

    printf("Postfix expression: %s\n", postfix);
}

int compute(char c, int op1, int op2) {
    int r;

    switch(c) {
        case '%': r = op1 % op2; break;
        case '/': r = op1 / op2; break;
        case '*': r = op1 * op2; break;
        case '+': r = op1 + op2; break;
        case '-': r = op1 - op2; break;
        case '^': r = (int)pow(op1, op2); break;
    }

    return r;
}

void evaluatepostfix(char postfix[]) {
    int top = -1;
    int stack[100];

    for(int i = 0; i < strlen(postfix); i++) {
        char c = postfix[i];

        if(isalnum(c)) {
            stack[++top] = c - '0';
        }
        else {
            int op2 = stack[top--];
            int op1 = stack[top--];
            int res = compute(c, op1, op2);
            stack[++top] = res;
        }
    }
    printf("The final result is %d\n", stack[top]);
}

int main() {
    char infix[100], postfix[100];
    printf("Enter the infix exp: ");
    scanf("%s", infix);
    infixpostfix(infix, postfix);
    evaluatepostfix(postfix);
    return 0;
}
