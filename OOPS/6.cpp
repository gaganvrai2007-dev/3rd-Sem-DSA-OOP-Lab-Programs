#include <iostream>
#include <string>
using namespace std;

class STUDENT
{
    string USN, Name;
    int Marks[3];
    float Average;

public:
    void read()
    {
        cout << "Enter USN: ";
        cin >> USN;

        cout << "Enter Name: ";
        cin >> Name;

        cout << "Enter marks in 3 tests: ";
        for (int i = 0; i < 3; i++)
            cin >> Marks[i];
    }

    void calculate()
    {
        int min = Marks[0];

        for (int i = 1; i < 3; i++)
        {
            if (Marks[i] < min)
                min = Marks[i];
        }

        Average = (Marks[0] + Marks[1] + Marks[2] - min) / 2.0;
    }

    void display()
    {
        cout << "\nUSN: " << USN;
        cout << "\nName: " << Name;
        cout << "\nAverage Marks: " << Average << endl;
    }
};

int main()
{
    STUDENT s[10];

    for (int i = 0; i < 10; i++)
    {
        cout << "\nEnter details of student " << i + 1 << endl;
        s[i].read();
        s[i].calculate();
    }

    cout << "\n--- Student Details ---\n";

    for (int i = 0; i < 10; i++)
        s[i].display();

    return 0;
}