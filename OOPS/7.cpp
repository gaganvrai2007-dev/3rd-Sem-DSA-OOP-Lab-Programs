/*
Write a C++ program to create a class called COMPLEX and implement the following 
overloading functions ADD that return a COMPLEX number.
i. ADD (a, s2) – where a is an integer (real part) and s2 is a complex number. 
ii. ADD (s1, s2) – where s1 and s2 are complex numbers.
*/
#include <iostream>
using namespace std;

class COMPLEX
{
    int real, imag;

public:
    void getData()
    {
        cout << "Enter real and imaginary parts: ";
        cin >> real >> imag;
    }
    void display()
    {
        cout << real << " + " << imag << "i" << endl;
    }
    COMPLEX ADD(int a, COMPLEX s2)
    {
        COMPLEX temp;
        temp.real = a + s2.real;
        temp.imag = s2.imag;
        return temp;
    }

    COMPLEX ADD(COMPLEX s1, COMPLEX s2)
    {
        COMPLEX temp;
        temp.real = s1.real + s2.real;
        temp.imag = s1.imag + s2.imag;
        return temp;
    }
};
int main()
{
    COMPLEX s1, s2, s3, s4;
    int a;
    cout << "Enter an integer: ";
    cin >> a;
    cout << "Enter first complex number:\n";
    s1.getData();
    cout << "Enter second complex number:\n";
    s2.getData();
    s3 = s1.ADD(a, s2);
    cout << "\nAddition of integer and complex number: ";
    s3.display();
    s4 = s1.ADD(s1, s2);
    cout << "Addition of two complex numbers: ";
    s4.display();
    return 0;
}



