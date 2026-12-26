#include <stdio.h>
void Read(int *p, int n);
void Display(int *p, int n);
void Reverse(int *p, int n);
int main()
{
    int a[10], n;
    int *p;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    p = a;

    Read(p, n);

    printf("\nArray before reverse:\n");
    Display(p, n);

    printf("\nArray after reverse:\n");
    Reverse(p, n);

    return 0;
}

void Read(int *p, int n)
{
    int i;

    printf("Enter array elements:\n");
    for(i = 0; i < n; i++)
    {
        scanf("%d", p + i);
    }
}

void Display(int *p, int n)
{
    int i;

    for(i = 0; i < n; i++)
    {
        printf("%d ", *(p + i));
    }
}

void Reverse(int *p, int n)
{
    int i, temp;

    for(i = 0; i < n / 2; i++)
    {
        temp = *(p + i);
        *(p + i) = *(p + n - 1 - i);
        *(p + n - 1 - i) = temp;
    }
    
    for(i = 0; i < n; i++)
    {
        printf("%d ", *(p + i));
    }
}

