#ifndef DATE_H
#define DATE_H

#include <string>
using std::string;

// Definition der Date-Klasse
class Date {
public:
    Date(int = 1, int = 1, int = 1900); // Standardkonstruktor
    Date(const Date&); // Kopierkonstruktor
    Date& operator=(const Date&); // Zuweisungsoperator
    ~Date(); // Destruktor

    std::string toString() const; // Gibt das Datum als String im Format dd.MM.yyyy zurück
    static Date fromString(const std::string&); // Statische Methode zur Umwandlung von string zu Date

private:
    unsigned int day;   // Tag (1-31) basierend auf dem Monat
    unsigned int month; // Monat (1-12)
    unsigned int year;  // Jahr (z.B. 2025)

    unsigned int checkDay(int) const; // Hilfsfunktion zur Validierung des Tages
};

#endif

