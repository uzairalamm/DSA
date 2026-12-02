#ifndef TICKET_H
#define TICKET_H

#include <iostream>
using namespace std;

class Ticket
{
    int ticketID;
    int flightID;
    int passengerID;
    string status;

public:
    Ticket() : ticketID(0000), flightID(0000), passengerID(0000), status("unknown") {}
    Ticket(int tID, int fID, int pID) : ticketID(tID), flightID(fID), passengerID(pID), status("Confirmed") {}
    virtual ~Ticket() {}
    virtual int getFare(int flightPrice) = 0;
    virtual string getType() = 0;

    int getTicketID() const { return ticketID; }
    int getFlightID() const { return flightID; }
    int getPassengerID() const { return passengerID; }
    string getStatus() const { return status; }
    void setStatus(string newStatus) { status = newStatus; }
    void display(int flightPrice)
    {
        cout << "Ticket " << ticketID << " | " << getType()
             << " | Passenger " << passengerID
             << " | Flight " << flightID
             << " | Fare: " << getFare(flightPrice)
             << " | Status: " << status << endl;
    }
};

class EconomyTicket : public Ticket
{
public:
    EconomyTicket(int tID, int fID, int pID) : Ticket(tID, fID, pID) {}
    int getFare(int flightPrice) override { return flightPrice; }
    string getType() override { return "Economy"; }
};

class BusinessTicket : public Ticket
{
public:
    BusinessTicket(int tID, int fID, int pID) : Ticket(tID, fID, pID) {}
    int getFare(int flightPrice) override { return flightPrice * 2; }
    string getType() override { return "Business"; }
};

#endif