#include <stdio.h>

void StrCat(char *PS1, char *PS2);

int main()
{
    char str1[100] = "SJCE", str2[50] = "Mysore";
    char *PS1, *PS2;

    PS1 = str1;
    PS2 = str2;

    printf("\nFirst string: %s", PS1);
    printf("\nSecond string: %s", PS2);

    StrCat(PS1, PS2);

    printf("\n\nAfter concatenation: %s", PS1);

    return 0;
}

void StrCat(char *PS1, char *PS2)
{
    while(*PS1 != '\0')
    {
        PS1++;
    }

    while(*PS2 != '\0')
    {
        *PS1 = *PS2;
        PS1++;
        PS2++;
    }

    *PS1 = '\0';
}
