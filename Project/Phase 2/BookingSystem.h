#ifndef BOOKINGSYSTEM_H
#define BOOKINGSYSTEM_H

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include "Airport.h"
#include "Flight.h"
#include "Passenger.h"
#include "Ticket.h"
using namespace std;

class BookingSystem
{
    unordered_map<int, Ticket *> tickets;
    vector<Airport> airports;
    vector<Flight> flights;
    vector<Passenger> passengers;
    int nextTicketId;

    bool airportExists(string code)
    {
        for (int i = 0; i < airports.size(); i++)
        {
            if (airports[i].getCode() == code)
            {
                return true;
            }
        }
        return false;
    }

    int findFlightIndex(int id)
    {
        for (int i = 0; i < flights.size(); i++)
        {
            if (flights[i].getFlightId() == id)
            {
                return i;
            }
        }
        return -1;
    }

    bool passengerExists(int id)
    {
        for (int i = 0; i < passengers.size(); i++)
        {
            if (passengers[i].getPassengerId() == id)
            {
                return true;
            }
        }
        return false;
    }

    string getCityByCode(string code)
    {
        for (int i = 0; i < airports.size(); i++)
        {
            if (airports[i].getCode() == code)
            {
                return airports[i].getCity();
            }
        }
        return "Unknown";
    }

public:
    BookingSystem() : nextTicketId(1001) {}
    ~BookingSystem()
    {
        for (unordered_map<int, Ticket *>::iterator it = tickets.begin(); it != tickets.end(); it++)
        {
            delete it->second;
        }
    }
    void addAirport()
    {
        string code, name, city;
        cout << "Enter airport code (like LHE): ";
        cin >> code;
        if (airportExists(code))
        {
            cout << "This airport already exists." << endl;
            return;
        }
        cout << "Enter airport name: ";
        cin >> name;
        cout << "Enter city: ";
        cin >> city;

        Airport newAirport(code, name, city);
        airports.push_back(newAirport);
        cout << "Airport added." << endl;
    }

    void showAirports()
    {
        if (airports.empty())
        {
            cout << "No airports yet." << endl;
            return;
        }
        for (int i = 0; i < airports.size(); i++)
        {
            airports[i].display();
        }
    }

    void addFlight()
    {
        int id, time, price, seats;
        string from, to;

        cout << "Enter flight ID: ";
        cin >> id;
        if (findFlightIndex(id) != -1)
        {
            cout << "This flight ID is already used." << endl;
            return;
        }

        cout << "Enter from airport code: ";
        cin >> from;
        cout << "Enter to airport code: ";
        cin >> to;

        if (!airportExists(from) || !airportExists(to))
        {
            cout << "Airport not found. Add the airport first." << endl;
            return;
        }

        if (from == to)
        {
            cout << "From and to airport cannot be the same." << endl;
            return;
        }

        cout << "Enter departure time (like 1430): ";
        cin >> time;
        cout << "Enter price: ";
        cin >> price;
        cout << "Enter total seats: ";
        cin >> seats;

        if (price <= 0 || seats <= 0)
        {
            cout << "Price and seats must be more than 0." << endl;
            return;
        }
        Flight newFlight(id, from, to, time, price, seats);
        flights.push_back(newFlight);
        cout << "Flight added." << endl;
    }

    void showFlights()
    {
        if (flights.empty())
        {
            cout << "No flights yet." << endl;
            return;
        }
        for (int i = 0; i < flights.size(); i++)
        {
            flights[i].display();
            cout << "   (" << getCityByCode(flights[i].getFromCode())
                 << " to " << getCityByCode(flights[i].getToCode()) << ")" << endl;
        }
    }

    void bookTicket()
    {
        int flightID, passengerID, ticketType;
        cout << "Enter flight ID: ";
        cin >> flightID;
        int flightIndex = findFlightIndex(flightID);
        if (flightIndex == -1)
        {
            cout << "Flight not found." << endl;
            return;
        }

        if (!flights[flightIndex].hasSeats())
        {
            cout << "Flight is full." << endl;
            return;
        }

        cout << "Enter passenger ID: ";
        cin >> passengerID;
        if (!passengerExists(passengerID))
        {
            string name, phone;
            cout << "New passenger. Enter name: ";
            cin >> name;
            cout << "Enter phone: ";
            cin >> phone;

            Passenger newPassenger(passengerID, name, phone);
            passengers.push_back(newPassenger);
            cout << "Passenger added." << endl;
        }

        cout << "Enter ticket type (1 for Economy, 2 for Business): ";
        cin >> ticketType;
        if (ticketType != 1 && ticketType != 2)
        {
            cout << "Invalid ticket type." << endl;
            return;
        }

        Ticket *newTicket;
        if (ticketType == 1)
            newTicket = new EconomyTicket(nextTicketId, flightID, passengerID);
        else
            newTicket = new BusinessTicket(nextTicketId, flightID, passengerID);

        tickets[nextTicketId] = newTicket;
        flights[flightIndex].addBooking();
        cout << "Ticket booked. Ticket ID: " << nextTicketId << endl;
        nextTicketId++;
    }

    void showPassengers()
    {
        if (passengers.empty())
        {
            cout << "No passengers yet." << endl;
            return;
        }
        for (int i = 0; i < passengers.size(); i++)
        {
            passengers[i].display();
        }
    }

    int findPassengerIndex(int id) const
    {
        for (int i = 0; i < passengers.size(); i++)
        {
            if (passengers[i].getPassengerId() == id)
            {
                return i;
            }
        }
        return -1;
    }
    void cancelTicket()
    {
        int ticketId;

        cout << "Enter ticket ID: ";
        cin >> ticketId;
        unordered_map<int, Ticket *>::iterator it = tickets.find(ticketId);
        if (it == tickets.end())
        {
            cout << "Ticket not found." << endl;
            return;
        }

        Ticket *ticket = it->second;
        if (ticket->getStatus() == "Cancelled")
        {
            cout << "This ticket is already cancelled." << endl;
            return;
        }

        ticket->setStatus("Cancelled");
        int flightIndex = findFlightIndex(ticket->getFlightID());
        flights[flightIndex].removeBooking();
        cout << "Ticket cancelled. The seat is free again." << endl;
    }
    void searchTicket()
    {
        int id;
        cout << "Enter ticket ID: ";
        cin >> id;

        unordered_map<int, Ticket *>::iterator it = tickets.find(id);
        if (it == tickets.end())
        {
            cout << "Ticket not found." << endl;
            return;
        }

        Ticket *ticket = it->second;
        int flightIndex = findFlightIndex(ticket->getFlightID());
        int passengerIndex = findPassengerIndex(ticket->getPassengerID());

        ticket->display(flights[flightIndex].getPrice());
        cout << "   Passenger name: " << passengers[passengerIndex].getName() << endl;
        cout << "   Route: " << flights[flightIndex].getFromCode()
             << " -> " << flights[flightIndex].getToCode() << endl;
    }

    void searchByRoute()
    {
        string from, to;
        bool found = false;
        int cheapest = -1;

        cout << "Enter from airport code: ";
        cin >> from;
        cout << "Enter to airport code: ";
        cin >> to;

        for (int i = 0; i < flights.size(); i++)
        {
            if (flights[i].getFromCode() == from && flights[i].getToCode() == to)
            {
                flights[i].display();
                found = true;
                if (cheapest == -1 || flights[i].getPrice() < cheapest)
                {
                    cheapest = flights[i].getPrice();
                }
            }
        }

        if (found)
        {
            cout << "Cheapest price on this route: " << cheapest << endl;
        }
        else
        {
            cout << "No direct flight found on this route." << endl;
        }
    }
};

#endif
