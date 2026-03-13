#ifndef DRACHENFLUG_H
#define DRACHENFLUG_H

#include "drachenreise.h"

class Drachenflug : public Drachenreise {
public:

    Drachenflug(std::string abf, std::string ank, std::string z, double e);
    Drachenflug(const json& j);

    Drachenflug(const Drachenflug& other) = delete;                      // Copy-Konstruktor
    Drachenflug& operator=(const Drachenflug& other) = delete;           // Copy-Zuweisung
    Drachenflug(Drachenflug&& other) noexcept;                  // Move-Konstruktor
    Drachenflug& operator=(Drachenflug&& other) noexcept;       // Move-Zuweisung
    ~Drachenflug() = default;                                             // Destruktor

    json to_json() const override;
    std::string getTyp() const override;

    // --------- getter ---------
    int getFlugNummer() const;
    std::string getZiel() const;
    double getEntfernung() const;

    // --------- setter ---------
    void setZiel(const std::string& newZiel);
    void setEntfernung(double newEntfernung);

private:
    std::string ziel;
    double entfernung;
    int flugNummer;
    static int naechsteFlugNummer;
};

#endif // DRACHENFLUG_H


