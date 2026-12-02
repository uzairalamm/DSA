#include <iostream>
#include "BookingSystem.h"
using namespace std;

int main()
{
    BookingSystem airline;
    int choice = -1;

    while (choice != 0)
    {
        cout << endl;
        cout << "===== Airline Reservation System =====" << endl;
        cout << "1. Add airport" << endl;
        cout << "2. Show airports" << endl;
        cout << "3. Add flight" << endl;
        cout << "4. Show flights" << endl;
        cout << "5. Book a ticket" << endl;
        cout << "6. Cancel a ticket" << endl;
        cout << "7. Search ticket by ID" << endl;
        cout << "8. Search flights by route" << endl;
        cout << "9. Show passengers" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
            cout << "Please enter a number." << endl;
            continue;
        }

        if (choice == 1)
            airline.addAirport();
        else if (choice == 2)
            airline.showAirports();
        else if (choice == 3)
            airline.addFlight();
        else if (choice == 4)
            airline.showFlights();
        else if (choice == 5)
            airline.bookTicket();
        else if (choice == 6)
            airline.cancelTicket();
        else if (choice == 7)
            airline.searchTicket();
        else if (choice == 8)
            airline.searchByRoute();
        else if (choice == 9)
            airline.showPassengers();
        else if (choice == 0)
            cout << "Goodbye." << endl;
        else
            cout << "Wrong choice, try again." << endl;
    }

    return 0;
}