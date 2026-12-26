#include <stdio.h>
#include <stdlib.h>
#define MAX 5

struct deque
{
    int arr[MAX];
    int *q;
    int front, rear, size, count;
};

void initialise(struct deque *p, int choice)
{
    p->front = -1;
    p->rear = -1;
    p->count = 0;

    if(choice == 1)
    {
        p->q = p->arr;
        p->size = MAX;
    }
    else
    {
        printf("Enter deque size: ");
        scanf("%d", &p->size);

        p->q = (int *)malloc(p->size * sizeof(int));
    }
}

void insertFront(struct deque *p)
{
    int x;

    if(p->count == p->size)
    {
        printf("Deque is full\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &x);

    if(p->count == 0)
    {
        p->front = p->rear = 0;
    }
    else
    {
        p->front = (p->front - 1 + p->size) % p->size;
    }

    p->q[p->front] = x;
    p->count++;
}

void insertRear(struct deque *p)
{
    int x;

    if(p->count == p->size)
    {
        printf("Deque is full\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &x);

    if(p->count == 0)
    {
        p->front = p->rear = 0;
    }
    else
    {
        p->rear = (p->rear + 1) % p->size;
    }

    p->q[p->rear] = x;
    p->count++;
}

void deleteFront(struct deque *p)
{
    if(p->count == 0)
    {
        printf("Deque is empty\n");
        return;
    }

    printf("Deleted element = %d\n", p->q[p->front]);

    if(p->count == 1)
    {
        p->front = p->rear = -1;
    }
    else
    {
        p->front = (p->front + 1) % p->size;
    }

    p->count--;
}

void deleteRear(struct deque *p)
{
    if(p->count == 0)
    {
        printf("Deque is empty\n");
        return;
    }

    printf("Deleted element = %d\n", p->q[p->rear]);

    if(p->count == 1)
    {
        p->front = p->rear = -1;
    }
    else
    {
        p->rear = (p->rear - 1 + p->size) % p->size;
    }

    p->count--;
}

void display(struct deque *p)
{
    int i, j;

    if(p->count == 0)
    {
        printf("Deque is empty\n");
        return;
    }

    j = p->front;

    for(i = 0; i < p->count; i++)
    {
        printf("%d ", p->q[j]);
        j = (j + 1) % p->size;
    }

    printf("\n");
}

int main()
{
    struct deque d;
    int choice, ch;

    printf("1. Static Allocation\n");
    printf("2. Dynamic Allocation\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice != 1 && choice != 2)
    {
        printf("Invalid choice\n");
        return 0;
    }

    initialise(&d, choice);
    printf("\n1.Insert Front\n2.Insert Rear\n");
    printf("3.Delete Front\n4.Delete Rear\n");
    printf("5.Exit\n");

    do
    {
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1: insertFront(&d);
                    display(&d);
                    break;

            case 2: insertRear(&d);
                    display(&d);
                    break;

            case 3: deleteFront(&d);
                    display(&d);
                    break;

            case 4: deleteRear(&d);
                    display(&d);
                    break;

            case 5: printf("Exiting\n");
                    break;

            default: printf("Invalid choice\n");
        }

    }while(ch != 5);

    if(choice == 2)
        free(d.q);

    return 0;
}