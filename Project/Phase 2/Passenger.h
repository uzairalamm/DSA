#ifndef PASSENGER_H
#define PASSENGER_H

#include <iostream>
#include <string>
using namespace std;

class Passenger
{
private:
    int passengerId;
    string name;
    string phone;

public:
    Passenger() : passengerId(0000), name("Unknown"), phone("Unknown") {}
    Passenger(int id, string passengerName, string passengerPhone)
    {
        passengerId = id;
        name = passengerName;
        phone = passengerPhone;
    }
    string getName() const { return name; }
    string getPhone() const { return phone; }
    int getPassengerId() const { return passengerId; }

    void display() const
    {
        cout << "Passenger " << passengerId << ": " << name << " | " << phone << endl;
    }
};

#endif