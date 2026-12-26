#include <iostream>
using namespace std;

// Call by value
void swapValue(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
    cout << "\na = " << a << " b = " << b;
    
}

// Call by pointer
void swapPointer(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
    cout << "\na = " << *a << " b = " << *b;
}

// Call by reference
void swapReference(int &a, int &b)
{
    int t = a;
    a = b;
    b = t;
    cout << "\na = " << a << " b = " << b;
}

int main()
{
    int a, b;

    cout << "Enter two values: ";
    cin >> a >> b;

    cout << "\nCall by Value:";
    swapValue(a, b);

    cout << "\n\nCall by Pointer:";
    swapPointer(&a, &b);

    cout << "\n\nCall by Reference:";
    swapReference(a, b);

    return 0;
}