#include <stdio.h>
#include <stdlib.h>
#define MAX 5

struct queue
{
    int arr[MAX];
    int *q;
    int front, rear, size;
};

void initialise(struct queue *p, int choice)
{
    p->front = -1;
    p->rear = -1;

    if(choice == 1)
    {
        p->q = p->arr;
        p->size = MAX;
    }
    else
    {
        printf("Enter queue size: ");
        scanf("%d", &p->size);

        p->q = (int *)malloc(p->size * sizeof(int));
    }
}

void enqueue(struct queue *p)
{
    int x;

    if((p->rear + 1) % p->size == p->front)
    {
        printf("Queue is full\n");
        return;
    }

    printf("Enter element: ");
    scanf("%d", &x);

    if(p->front == -1)
        p->front = 0;

    p->rear = (p->rear + 1) % p->size;
    p->q[p->rear] = x;
}

void dequeue(struct queue *p)
{
    if(p->front == -1)
    {
        printf("Queue is empty\n");
        return;
    }

    printf("Deleted element = %d\n", p->q[p->front]);

    if(p->front == p->rear)
    {
        p->front = -1;
        p->rear = -1;
    }
    else
        p->front = (p->front + 1) % p->size;
}

void display(struct queue *p)
{
    int i;

    if(p->front == -1)
    {
        printf("Queue is empty\n");
        return;
    }

    i = p->front;

    while(1)
    {
        printf("%d ", p->q[i]);

        if(i == p->rear)
            break;

        i = (i + 1) % p->size;
    }

    printf("\n");
}

int main()
{
    struct queue q;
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

    initialise(&q, choice);
    printf("\n1.Enqueue\n2.Dequeue\n3.Display\n4.Exit\n");
    do
    {
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1: enqueue(&q);
                    break;

            case 2: dequeue(&q);
                    break;

            case 3: display(&q);
                    break;

            case 4: printf("Exiting\n");
                    break;

            default: printf("Invalid choice\n");
        }

    }while(ch != 4);

    if(choice == 2)
        free(q.q);

    return 0;
}