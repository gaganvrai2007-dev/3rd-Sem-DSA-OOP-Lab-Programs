#include <iostream>
#include <string>
using namespace std;

class EMPLOYEE {
    int Employee_Number;
    string Employee_Name;
    int Basic;
    float DA, IT, Gross_Salary, Net_Salary;

public:
    void read() {
        cout << "Enter Employee Number: ";
        cin >> Employee_Number;

        cout << "Enter Employee Name: ";
        cin >> Employee_Name;

        cout << "Enter Basic Salary: ";
        cin >> Basic;
    }

    void calculate() {
        DA = 0.52 * Basic;
        Gross_Salary = Basic + DA;
        IT = 0.30 * Gross_Salary;
        Net_Salary = Gross_Salary - IT;
    }

    void display() {
        cout << "\nEmployee Number: " << Employee_Number;
        cout << "\nEmployee Name: " << Employee_Name;
        cout << "\nBasic Salary: " << Basic;
        cout << "\nDA: " << DA;
        cout << "\nIT: " << IT;
        cout << "\nNet Salary: " << Net_Salary << endl;
    }
};

int main() {
    int n;
    cout << "Enter number of employees: ";
    cin >> n;

    EMPLOYEE e[100];

    for (int i = 0; i < n; i++) {
        e[i].read();
        e[i].calculate();
        e[i].display();
    }

    return 0;
}