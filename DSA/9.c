#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include<math.h>

int precedence(char c)
{
    if (c == '^')
        return 3;
    else if (c == '*' || c == '/' || c == '%')
        return 2;
    else if (c == '+' || c == '-')
        return 1;
    else
        return -1;
}

char Associativity(char c)
{
    if (c == '^')
        return 'R';
    else
        return 'L';
}

int compute(char c, int op1, int op2)
{
    switch (c)
    {
        case '+': return op1 + op2;
        case '-': return op1 - op2;
        case '*': return op1 * op2;
        case '/': return op1 / op2;
        case '%': return op1 % op2;
        case '^': return pow(op1, op2);
        default: return 0;
    }
}

void infixtopostfix(char infix[], char postfix[], int reverse)
{
    char stack[100];
    int top = -1;
    int j = 0;
    int len = strlen(infix);

    for (int i = 0; i < len; i++)
    {
        char c = infix[i];

        if (c == ' ')
            continue;

        if (isalnum(c))
        {
            postfix[j++] = c;
        }
        else if (c == '(')
        {
            stack[++top] = c;
        }
        else if (c == ')')
        {
            while (top >= 0 && stack[top] != '(')
                postfix[j++] = stack[top--];

            if (top >= 0)
                top--;
        }
        else
        {
            while (top >= 0 && stack[top] != '(' &&
                  (precedence(stack[top]) > precedence(c) ||
                  (precedence(stack[top]) == precedence(c) &&
                  ((!reverse && Associativity(c) == 'L') ||
                   (reverse && Associativity(c) == 'R')))))
            {
                postfix[j++] = stack[top--];
            }

            stack[++top] = c;
        }
    }

    while (top >= 0)
        postfix[j++] = stack[top--];

    postfix[j] = '\0';
}


void reverseinfix(char infix[])
{
    int n = strlen(infix);

    for (int i = 0; i < n / 2; i++)
    {
        char temp = infix[i];
        infix[i] = infix[n - 1 - i];
        infix[n - 1 - i] = temp;
    }

    for (int i = 0; i < n; i++)
    {
        if (infix[i] == '(')
            infix[i] = ')';
        else if (infix[i] == ')')
            infix[i] = '(';
    }
}


void infixtoprefix(char infix[], char prefix[])
{
    char temp[100];

    strcpy(temp, infix);

    reverseinfix(temp);

    prefix[0] = '\0';

    infixtopostfix(temp, prefix, 1);

    reverseinfix(prefix);
}

// Function to check numeric expression
int canEvaluate(char exp[])
{
    for (int i = 0; exp[i] != '\0'; i++)
    {
        if (isalpha(exp[i]))
            return 0;
    }

    return 1;
}

// Function to evaluate postfix expression
void evaluatepostfix(char postfix[])
{
    int stack[100];
    int top = -1;

    for (int i = 0; postfix[i] != '\0'; i++)
    {
        char c = postfix[i];

        if (isdigit(c))
        {
            stack[++top] = c - '0';
        }
        else
        {
            int op2 = stack[top--];
            int op1 = stack[top--];

            int res = compute(c, op1, op2);

            stack[++top] = res;
        }
    }

    printf("The final result is: %d\n", stack[top]);
}


void evaluateprefix(char prefix[])
{
    int stack[100];
    int top = -1;
    int len = strlen(prefix);

    for (int i = len - 1; i >= 0; i--)
    {
        char c = prefix[i];

        if (isdigit(c))
        {
            stack[++top] = c - '0';
        }
        else
        {
            int op1 = stack[top--];
            int op2 = stack[top--];

            int res = compute(c, op1, op2);

            stack[++top] = res;
        }
    }

    printf("The final result is: %d\n", stack[top]);
}


int main()
{
    char infix[100], postfix[100], prefix[100];
    int choice;

    do
    {
        printf("\n----- MENU -----\n");
        printf("1. Infix to Postfix and Evaluation\n");
        printf("2. Infix to Prefix and Evaluation\n");
        printf("3. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        getchar();

        switch (choice)
        {
            case 1:
                printf("Enter the infix expression: ");

                fgets(infix, sizeof(infix), stdin);
                infix[strcspn(infix, "\n")] = '\0';

                postfix[0] = '\0';

                infixtopostfix(infix, postfix, 0);

                printf("Postfix expression: %s\n", postfix);

                if (canEvaluate(infix))
                    evaluatepostfix(postfix);
                else
                    printf("Evaluation requires numeric operands.\n");

                break;

            case 2:
                printf("Enter the infix expression: ");

                fgets(infix, sizeof(infix), stdin);
                infix[strcspn(infix, "\n")] = '\0';

                prefix[0] = '\0';

                infixtoprefix(infix, prefix);

                printf("Prefix expression: %s\n", prefix);

                if (canEvaluate(infix))
                    evaluateprefix(prefix);
                else
                    printf("Evaluation requires numeric operands.\n");

                break;

            case 3:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 3);

    return 0;
}