#include <stdio.h>

int main()
{
    int a[10], n, i;
    int *p;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    p = a;

    printf("Enter array elements:\n");
    for(i = 0; i < n; i++)
    {
        scanf("%d", p + i);
    }

    printf("\nArray elements are:\n");
    for(i = 0; i < n; i++)
    {
        printf("%d ", *(p + i));
    }

    printf("\n\nArray in reverse order:\n");
    for(i = n - 1; i >= 0; i--)
    {
        printf("%d ", *(p + i));
    }

    return 0;
}