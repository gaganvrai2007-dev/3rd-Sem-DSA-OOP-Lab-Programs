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

void reverse(char str[]) {
    int n = strlen(str);
    for(int i = 0; i < n/2; i++) {
        char temp = str[i];
        str[i] = str[n-1-i];
        str[n-1-i] = temp;
    }
    for(int i = 0; i < n; i++) {
        if(str[i] == '(')
            str[i] = ')';
        else if(str[i] == ')')
            str[i] = '(';
    }
}
void infixprefix(char infix[], char prefix[]) {
    char stack[100], postfix[100];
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
    strcpy(prefix, postfix);
    int n = strlen(prefix);
    for(int i = 0; i < n/2; i++) {
        char temp = prefix[i];
        prefix[i] = prefix[n-1-i];
        prefix[n-1-i] = temp;
    }
    printf("Prefix expression: %s\n", prefix);
}
int compute(char c, int op1, int op2) {
    int r = 0;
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
void evaluateprefix(char prefix[]) {
    int top = -1;
    int stack[100];
    for(int i = strlen(prefix)-1; i >= 0; i--) {
        char c = prefix[i];
        if(isdigit(c)) {
            stack[++top] = c - '0';
        }
        else {
            int op1 = stack[top--];
            int op2 = stack[top--];
            int res = compute(c, op1, op2);
            stack[++top] = res;
        }
    }
    printf("The final result is %d\n", stack[top]);
}

int main() {
    char infix[100], prefix[100];
    printf("Enter the infix exp: ");
    scanf("%s", infix);
    reverse(infix);
    infixprefix(infix, prefix);
    evaluateprefix(prefix);
    return 0;
}
