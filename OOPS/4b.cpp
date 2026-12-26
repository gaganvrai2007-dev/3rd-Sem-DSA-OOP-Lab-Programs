#include <iostream>
using namespace std;
class Sumation
{
public:
    void sum_two_nums(int a, int b)
    {
        cout << "Sum = " << a + b << endl;
    }

    void sum_two_nums(double a, double b)
    {
       cout << "Sum = " << a + b << endl;
    }
};
int main()
{
    int a, b;
    double c, d;
    cin >> a >> b >> c >> d;
    Sumation s;
    s.sum_two_nums(a, b);
    s.sum_two_nums(c, d);
    return 0;
}