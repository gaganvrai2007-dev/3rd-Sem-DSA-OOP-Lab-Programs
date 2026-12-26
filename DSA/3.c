#include <stdio.h>

struct Time1
{
    int hr, min, sec;
};
typedef struct Time1 TIME;

/* Read time */
void read(TIME *t)
{
    printf("Enter hour, minute and second: ");
    scanf("%d%d%d", &t->hr, &t->min, &t->sec);
}

/* Display time */
void display(TIME *t)
{
    printf("Time = %02d:%02d:%02d\n", t->hr, t->min, t->sec);
}

/* Update time by 1 second */
void update(TIME *t)
{

    if (t->sec >= 60)
    {

        t->min++;
        t->sec = t->sec % 60;
    }

    if (t->min >= 60)
    {
        t->hr++;
        t->min = t->min % 60;
    }

    if (t->hr >= 24)
    {
        t->hr = 0;
        t->min = t->min % 60;
        t->sec = t->sec % 60;
    }
}

/* Add two times */
void add(TIME *t1, TIME *t2, TIME *t3)
{
    t3->hr = t1->hr + t2->hr;
    t3->min = t1->min + t2->min;
    t3->sec = t1->sec + t2->sec;

    update(t3);
}

int main()
{
    TIME T1, T2, T3;
    int choice;

    printf("1. Read Time\n2. Display Time\n3. Update Time\n4. Add Two Times\n5. Exit\n");

   do
    { 
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                read(&T1);  read(&T2);
                break;

            case 2:
                display(&T1); display(&T2);
                break;

            case 3:
                T1.sec++;  T2.sec++;
                update(&T1); update(&T2);
                printf("Updated Time 1: ");
                display(&T1);
                printf("Updated Time 2: ");
                display(&T2);
                break;

            case 4:
                add(&T1, &T2, &T3);
                printf("Added Time: ");
                display(&T3);
                break;

            case 5:
                printf("Exiting...\n");
                return 0;
                break;

            default:
                printf("Invalid choice\n");
        }

    } while(choice != 5);

    return 0;
}