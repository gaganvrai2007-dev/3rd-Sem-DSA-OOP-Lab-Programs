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
    p->front = 0;
    p->rear = -1;

    if(choice == 1)
    {
        p->q = p->arr;
        p->size = MAX;
    }
    else
    {
        printf("Enter size: ");
        scanf("%d", &p->size);

        p->q = (int *)malloc(p->size * sizeof(int));
    }
}

/* DESIGN 1 - Normal Insertion */

void insert1(struct queue *p, int ele)
{
    if(p->rear == p->size - 1)
    {
        printf("Queue is full\n");
        return;
    }

    p->rear++;
    p->q[p->rear] = ele;
}

/* DESIGN 1 - Priority Deletion */

void delete1(struct queue *p)
{
    int i, min, pos;

    if(p->rear == -1)
    {
        printf("Queue is empty\n");
        return;
    }

    min = p->q[p->front];
    pos = p->front;

    for(i = p->front + 1; i <= p->rear; i++)
    {
        if(min > p->q[i])
        {
            min = p->q[i];
            pos = i;
        }
    }

    printf("Deleted element = %d\n", min);

    for(i = pos; i < p->rear; i++)
    {
        p->q[i] = p->q[i+1];
    }

    p->rear--;
}

/* DESIGN 2 - Priority Insertion */

void insert2(struct queue *p, int ele)
{
    int i;

    if(p->rear == p->size - 1)
    {
        printf("Queue is full\n");
        return;
    }

    i = p->rear;

    while(i >= p->front && p->q[i] > ele)
    {
        p->q[i+1] = p->q[i];
        i--;
    }

    p->q[i+1] = ele;
    p->rear++;
}

/* DESIGN 2 - Normal Deletion */

void delete2(struct queue *p)
{
    if(p->rear == -1)
    {
        printf("Queue is empty\n");
        return;
    }

    printf("Deleted element = %d\n", p->q[p->front]);

    p->front++;

    if(p->front > p->rear)
    {
        p->front = 0;
        p->rear = -1;
    }
}

/* DISPLAY */

void display(struct queue *p)
{
    int i;

    if(p->rear == -1)
    {
        printf("Queue is empty\n");
        return;
    }

    for(i = p->front; i <= p->rear; i++)
    {
        printf("%d ", p->q[i]);
    }

    printf("\n");
}

int main()
{
    struct queue q;
    int choice, design, ch, ele;

    printf("1.Static Allocation\n");
    printf("2.Dynamic Allocation\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if(choice != 1 && choice != 2)
        return 0;

    initialise(&q, choice);

    printf("\n1.Design 1(Deletion based on priority)\n");
    printf("2.Design 2(Insertion based on priority)\n");
    printf("Enter design: ");
    scanf("%d", &design);

    if(design != 1 && design != 2)
    {
        if(choice == 2)
            free(q.q);

        return 0;
    }

    printf("\n1.Insert\n2.Delete\n3.Display\n4.Exit\n");
    do
    {
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch(ch)
        {
            case 1:
                printf("Enter element: ");
                scanf("%d", &ele);

                if(design == 1)
                    insert1(&q, ele);
                else
                    insert2(&q, ele);

                break;

            case 2:
                if(design == 1)
                    delete1(&q);
                else
                    delete2(&q);

                break;

            case 3:
                display(&q);
                break;

            case 4:
                printf("Exiting\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    }while(ch != 4);

    if(choice == 2)
        free(q.q);

    return 0;
}
