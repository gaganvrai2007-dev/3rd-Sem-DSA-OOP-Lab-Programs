#include <stdio.h>
void Read(int *p, int n,int m);
void Display(int *p, int n, int m);

int main()
{
    int a[10][10], n, m, *p;

    printf("Enter number of rows and columns: ");
    scanf("%d %d", &n, &m);

    p = &a[0][0];

    Read(p, n , m);
    Display(p, n , m);

    return 0;
}

void Read(int *p, int n, int m)
{

    printf("Enter array elements:\n");
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            scanf("%d", p + i * m + j);
        }
    }
}

void Display(int *p, int n, int m)
{
    printf("The array elements are:\n");
    for(int i = 0; i < n; i++)
    {
        for(int j = 0; j < m; j++)
        {
            printf("%d ", *(p + i * m + j));
        }
        printf("\n");
    }
}



