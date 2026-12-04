#include <iostream>
#include <limits>

#include "Database.h"
#include "Logger.h"

using namespace std;

int main() {
    Logger::getInstance().log("RUET Event Management System started");

    Database database;

    if (!database.connect("ruet_events.db")) {
        return 1;
    }

    if (!database.createTables()) {
        return 1;
    }

    int choice;

    while (true) {
        cout << "\n===== RUET CAMPUS EVENT MANAGEMENT =====\n";
        cout << "1. Add Event\n";
        cout << "2. View All Events\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            Event event;

            cout << "Enter event title: ";
            getline(cin, event.title);

            cout << "Enter description: ";
            getline(cin, event.description);

            cout << "Enter date (YYYY-MM-DD): ";
            getline(cin, event.date);

            cout << "Enter venue: ";
            getline(cin, event.venue);

            if (database.addEvent(event)) {
                cout << "\nEvent added successfully!\n";
                Logger::getInstance().log("New event added");
            } else {
                cout << "\nFailed to add event.\n";
            }
        }
        else if (choice == 2) {
            vector<Event> events = database.getAllEvents();

            if (events.empty()) {
                cout << "\nNo events found.\n";
            }

            for (const Event& event : events) {
                cout << "\nEvent ID: " << event.id << endl;
                cout << "Title: " << event.title << endl;
                cout << "Description: " << event.description << endl;
                cout << "Date: " << event.date << endl;
                cout << "Venue: " << event.venue << endl;
                cout << "-----------------------------\n";
            }
        }
        else if (choice == 3) {
            Logger::getInstance().log("Application closed");
            cout << "Thank you for using the system!\n";
            break;
        }
        else {
            cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}