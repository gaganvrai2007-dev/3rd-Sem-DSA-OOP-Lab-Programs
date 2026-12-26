#include <iostream>
using namespace std;

// Base class
class Vehicle
{
public:
    void vehicle()
    {
        cout << "I am a vehicle" << endl;
    }
};

// Derived class from Vehicle
class FourWheeler : public Vehicle
{
public:
    void fourWheeler()
    {
        cout << "I have four wheels" << endl;
    }
};

// Derived class from FourWheeler
class Car : public FourWheeler
{
public:
    void car()
    {
        cout << "I am a car" << endl;
    }
};

int main()
{
    // Creating object of Car class
    Car c;

    // Calling all the methods
    c.car();
    c.fourWheeler();
    c.vehicle();

    return 0;
}
