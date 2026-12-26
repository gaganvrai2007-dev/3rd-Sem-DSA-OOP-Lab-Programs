
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

// Structure for static stack
struct staticStack
{
    int item[MAX];
    int top;
};

// Structure for linked list node
struct node
{
    int data;
    struct node *link;
};

// Structure for dynamic stack
struct dynamicStack
{
    int count;
    struct node *top;
};

// STATIC STACK OPERATIONS

void pushStatic(struct staticStack *s, int val)
{
    if (s->top == MAX - 1)
    {
        printf("Stack Overflow\n");
        return;
    }

    s->item[++s->top] = val;
    printf("Element pushed successfully\n");
}

int popStatic(struct staticStack *s)
{
    if (s->top == -1)
    {
        printf("Stack Underflow\n");
        return -1;
    }

    return s->item[s->top--];
}

int peekStatic(struct staticStack *s)
{
    if (s->top == -1)
    {
        printf("Stack is Empty\n");
        return -1;
    }

    return s->item[s->top];
}

void displayStatic(struct staticStack *s)
{
    int i;

    if (s->top == -1)
    {
        printf("Stack is Empty\n");
        return;
    }

    printf("Stack elements:\n");

    for (i = s->top; i >= 0; i--)
        printf("%d\n", s->item[i]);
}

// DYNAMIC STACK OPERATIONS

void pushDynamic(struct dynamicStack *s, int val)
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    newnode->data = val;
    newnode->link = s->top;
    s->top = newnode;
    s->count++;

    printf("Element pushed successfully\n");
}

int popDynamic(struct dynamicStack *s)
{
    struct node *temp;
    int d;

    if (s->count == 0)
    {
        printf("Stack is Empty\n");
        return -1;
    }

    temp = s->top;
    d = temp->data;

    s->top = temp->link;

    free(temp);
    s->count--;

    return d;
}

int peekDynamic(struct dynamicStack *s)
{
    if (s->count == 0)
    {
        printf("Stack is Empty\n");
        return -1;
    }

    return s->top->data;
}

void displayDynamic(struct dynamicStack *s)
{
    struct node *temp;

    if (s->count == 0)
    {
        printf("Stack is Empty\n");
        return;
    }

    temp = s->top;

    printf("Stack elements:\n");

    while (temp != NULL)
    {
        printf("%d\n", temp->data);
        temp = temp->link;
    }
}

// MAIN FUNCTION

int main()
{
    struct staticStack ss;
    struct dynamicStack ds;

    int type, ch, val, d;

    ss.top = -1;
    ds.count = 0;
    ds.top = NULL;

    printf("Choose Stack Implementation:\n");
    printf("1. Static Memory Allocation (Array)\n");
    printf("2. Dynamic Memory Allocation (Linked List)\n");

    printf("Enter your choice: ");
    scanf("%d", &type);

    if (type != 1 && type != 2)
    {
        printf("Invalid choice\n");
        return 0;
    }
        printf("\n--- STACK OPERATIONS ---\n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. PEEK\n");
        printf("4. DISPLAY\n");
        printf("5. EXIT\n");

    while (1)
    {
        printf("Enter your choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
            case 1:
                printf("Enter element: ");
                scanf("%d", &val);

                if (type == 1)
                    pushStatic(&ss, val);
                else
                    pushDynamic(&ds, val);
                break;

            case 2:
                if (type == 1)
                    d = popStatic(&ss);
                else
                    d = popDynamic(&ds);

                if (d != -1)
                    printf("Deleted element = %d\n", d);
                break;

            case 3:
                if (type == 1)
                    d = peekStatic(&ss);
                else
                    d = peekDynamic(&ds);

                if (d != -1)
                    printf("Top element = %d\n", d);
                break;

            case 4:
                if (type == 1)
                    displayStatic(&ss);
                else
                    displayDynamic(&ds);
                break;

            case 5:
                while (ds.top != NULL)
                    popDynamic(&ds);

                printf("Exiting program...\n");
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}