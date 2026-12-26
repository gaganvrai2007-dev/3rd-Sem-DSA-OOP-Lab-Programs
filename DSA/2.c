#include <stdio.h>
#include <stdlib.h>

struct Student
{
    char name[30];
    int reg_no;
    float marks[3];
    float avg;
};

typedef struct Student STUD;

void Read(STUD *s, int n);
void Compute_avg(STUD *s, int n);
void Display(STUD *s, int n);

int main()
{
    STUD *s;
    int n, choice;

    printf("Enter number of students: ");
    scanf("%d", &n);

    s = (STUD *)malloc(n * sizeof(STUD));

    if(s == NULL)
    {
        printf("Memory allocation failed");
        return 0;
    }

    do
    {
        printf("\n\n----- MENU -----");
        printf("\n1. Read Student Information");
        printf("\n2. Display Student Information");
        printf("\n3. Compute Average");
        printf("\n4. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                Read(s, n);
                break;

            case 2:
                Display(s, n);
                break;

            case 3:
                Compute_avg(s, n);
                printf("\nAverage calculated successfully.\n");
                Display(s, n);
                break;

            case 4:
                printf("\nExiting...");
                break;

            default:
                printf("\nInvalid choice!");
        }

    } while(choice != 4);

    free(s);

    return 0;
}


void Read(STUD *s, int n)
{
    int i, j;

    for(i = 0; i < n; i++)
    {
        printf("\nEnter details of student %d\n", i + 1);

        printf("Enter name: ");
        scanf("%s", (s + i)->name);

        printf("Enter register number: ");
        scanf("%d", &(s + i)->reg_no);

        printf("Enter marks in 3 tests: ");
        for(j = 0; j < 3; j++)
        {
            scanf("%f", &(s + i)->marks[j]);
        }
    }
}


void Compute_avg(STUD *s, int n)
{
    int i;
    float small;

    for(i = 0; i < n; i++)
    {
        if(s[i].marks[0] < s[i].marks[1] &&
           s[i].marks[0] < s[i].marks[2])
            small = s[i].marks[0];

        else if(s[i].marks[1] < s[i].marks[2])
            small = s[i].marks[1];

        else
            small = s[i].marks[2];

        s[i].avg = (s[i].marks[0] +
                    s[i].marks[1] +
                    s[i].marks[2] - small) / 2.0;
    }
}

void Display(STUD *s, int n)
{
    int i;

    for(i = 0; i < n; i++)
    {
        printf("\nName = %s", (s + i)->name);
        printf("\nRegister No = %d", (s + i)->reg_no);

        printf("\nMarks = ");
        printf("%.2f %.2f %.2f",
               (s + i)->marks[0],
               (s + i)->marks[1],
               (s + i)->marks[2]);

        printf("\nAverage of best two = %.2f\n",
               (s + i)->avg);
    }
}
