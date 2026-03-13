#ifndef REISEPLAN_H
#define REISEPLAN_H

#include "drachenreise.h"
#include <vector>
#include <memory>
#include <string>
#include "date.h"

class Reiseplan {

public:
    Reiseplan(std::string start="unbekannt", std::string ziel="unbekannt");
    Reiseplan(const json& j);
    ~Reiseplan();

    json to_json() const;
    void addReise(std::unique_ptr<Drachenreise> r);
    void addPassagier(std::string name);

    // --------- getter ---------
    std::string getStartOrt() const;
    std::string getZielOrt() const;
    double getGesamtpreis() const;
    int getReiseplanNummer() const;
    std::string& getName();
    vector<Drachenreise*>& getReiseabschnitte();
    vector<std::string>& getPassagiere();
    bool loescheDrachenreise(int reiseNummer);
    bool loeschePassagier(string name);

    vector<std::string> getPassagierListe() const;

    void aktualisiereZeitraum();

    void addReisen(std::unique_ptr<Drachenreise> reise);

    Date getBeginn() const;

    Date getEnde() const;

    double berechnePreisFuerPassagier(const std::string& name) const;

    double berechneGesamtpreis() const;

    vector<Drachenreise*> getReisen() const;

    void sortiereReisen();

private:
    static int naechsteNummer;
    int reiseplanNummer;
    std::string name;
    std::string startOrt;
    std::string zielOrt;
    std::vector<std::unique_ptr<Drachenreise>> reisen;
    vector<std::string> passagierListe;
    Date beginn;
    Date ende;

    mutable std::vector<Drachenreise*> reisen_rohzeiger_cache;
};

#endif // REISEPLAN_H


