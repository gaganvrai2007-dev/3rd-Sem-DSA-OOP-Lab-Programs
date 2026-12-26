#include <stdio.h>

/// @brief 
/// @return 
int main()
{
    int X;
    int *P3;
    int **P2;
    int ***P1;

    printf("Enter value of X: ");
    scanf("%d", &X);

    P3 = &X;
    P2 = &P3;
    P1 = &P2;

    printf("\nValue of X using P3 = %d", *P3);
    printf("\nValue of X using P2 = %d", **P2);
    printf("\nValue of X using P1 = %d", ***P1);

    return 0;
}