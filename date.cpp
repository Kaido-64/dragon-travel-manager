#include "date.h"
#include <iostream>
#include <sstream>
#include <iomanip>

using namespace std;

Date::Date(int dy, int mn, int yr) {
    if (mn > 0 && mn <= 12) { // Monat validieren
        month = mn;
    } else {
        month = 1; // Ungültiger Monat wird auf 1 gesetzt
        cerr << "Invalid month (" << mn << ") set to 1.\n";
    }

    year = yr; // Jahr festlegen
    day = checkDay(dy); // Tag validieren

    cerr << "Date object constructor for date ";
    cerr << toString();
    cerr << endl;
}

Date::Date(const Date& d) {
    day = d.day;
    month = d.month;
    year = d.year;

    cerr << "Date object copy constructor for date ";
    cerr << toString();
    cerr << endl;
}

Date& Date::operator=(const Date& d) {
    if (this != &d) {
        day = d.day;
        month = d.month;
        year = d.year;
    }

    cerr << "Date object assignment operator for date ";
    cerr << toString();
    cerr << endl;

    return *this;
}

Date::~Date() {
    cerr << "Date object destructor for date ";
    cerr << toString();
    cerr << endl;
}

string Date::toString() const {
    stringstream sout;
    sout << setfill('0') << setw(2) << day << '.'
         << setw(2) << month << '.' << year;
    return sout.str();
}

unsigned int Date::checkDay(int testDay) const {
    static const int daysPerMonth[13] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    // Prüfen, ob der Tag innerhalb der zulässigen Tage für den Monat liegt
    if (testDay > 0 && testDay <= daysPerMonth[month])
        return testDay;

    // Februar 29 für Schaltjahre prüfen
    if (month == 2 && testDay == 29 && (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0)))
        return testDay;

    cerr << "Invalid day (" << testDay << ") set to 1.\n";
    return 1; // Ungültiger Tag wird auf 1 gesetzt
}

// Umwandlung von einem String im Format "dd.MM.yyyy" in ein Date-Objekt
Date Date::fromString(const std::string& dateStr) {
    int day, month, year;
    char delimiter1, delimiter2;

    // Versuche, den String zu parsen (Format: dd.MM.yyyy)
    stringstream ss(dateStr);
    ss >> day >> delimiter1 >> month >> delimiter2 >> year;

    // Falls das Format nicht korrekt ist, Fehler ausgeben
    if (ss.fail() || delimiter1 != '.' || delimiter2 != '.') {
        cerr << "Invalid date format.\n";
        return Date(); // Rückgabe eines Standardwertes (1.1.1900), wenn das Format ungültig ist
    }

    return Date(day, month, year); // Ein Date-Objekt mit den geparsten Werten erstellen
}

