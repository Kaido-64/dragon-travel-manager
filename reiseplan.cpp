#include "reiseplan.h"
#include "drachenflug.h"
#include "nachtlager.h"

int Reiseplan::naechsteNummer = 1;

Reiseplan::Reiseplan(string start, std::string ziel)
    : reiseplanNummer(naechsteNummer++), startOrt(start), zielOrt(ziel) {
    name = "Reiseplan " + to_string(reiseplanNummer);
}

Reiseplan::Reiseplan(const json& j) {
    reiseplanNummer = j["reiseplanNummer"];
    name = j["name"];
    passagierListe = j["passagiere"];

    if (reiseplanNummer >= naechsteNummer) {
        naechsteNummer = reiseplanNummer + 1;
    }

    for (const auto& r : j["reiseabschnitte"]) {
        std::string typ = r["typ"];
        std::unique_ptr<Drachenreise> rObj;
        if (typ == "drachenflug") {
            rObj = std::make_unique<Drachenflug> (r);
        } else if (typ == "nachtlager") {
            rObj = std::make_unique<Nachtlager> (r);
        }
        if (rObj) {
            rObj->setReiseplan(this);  // <<< WICHTIG: setze den Rückverweis
            reisen.push_back(std::move(rObj));
        }
    }
    sortiereReisen();
}

json Reiseplan::to_json() const {
    json j;
    j["reiseplanNummer"] = reiseplanNummer;
    j["passagiere"] = passagierListe;
    j["name"] = name;
    j["reiseabschnitte"] = json::array();

    for (const auto& reise : reisen) {
        j["reiseabschnitte"].push_back(reise->to_json());  // Polymorphe Methode in Drachenflug/Nachtlager
    }

    return j;
}

Reiseplan::~Reiseplan() {}


void Reiseplan::addReise(std::unique_ptr<Drachenreise> reise) {
    reise->setReiseplan(this);  // Setzt die Rückreferenz: Drachenreise soll ihren Reiseplan kennen
    reisen.push_back(std::move(reise));
    aktualisiereZeitraum();

    sortiereReisen();
}


void Reiseplan::addPassagier(string name) {
    passagierListe.push_back(name);
}

string Reiseplan::getStartOrt() const
{
    return startOrt;
}

// --------- getter ---------
int Reiseplan::getReiseplanNummer() const { return reiseplanNummer; }
string& Reiseplan::getName() { return name; }
string Reiseplan::getZielOrt() const { return zielOrt; }
vector<string>& Reiseplan::getPassagiere() { return passagierListe; }

bool Reiseplan::loescheDrachenreise(int reiseNummer)
{
    for (auto it = reisen.begin(); it != reisen.end(); ++it)
    {
        if ((*it)->getReiseNummer() == reiseNummer)
        {
            reisen.erase(it);
            return true;
        }
    }
    return false;
}

bool Reiseplan::loeschePassagier(string name)
{
    for (auto it = passagierListe.begin(); it != passagierListe.end(); ++it)
    {
        if (*it == name)
        {
            passagierListe.erase(it);
            return true;
        }
    }
    return false;
}

vector<std::string> Reiseplan::getPassagierListe() const
{
    return passagierListe;
}

void Reiseplan::aktualisiereZeitraum()
{
    if(reisen.empty())
    {
        startOrt = "";
        zielOrt = "";
    }
    else
    {
        startOrt = reisen.front()->getAbfahrt();  // z. B. "2025-05-01"
        zielOrt = reisen.back()->getAnkunft();    // z. B. "2025-05-07"
    }
}

void Reiseplan::addReisen(std::unique_ptr<Drachenreise> reise)
{
    reise->setReiseplan(this);
    reisen.push_back(std::move(reise));
    aktualisiereZeitraum(); // <<< hier
}

Date Reiseplan::getBeginn() const
{
    return beginn;
}

Date Reiseplan::getEnde() const
{
    return ende;
}

double Reiseplan::berechnePreisFuerPassagier(const string &name) const
{
    if (std::find(passagierListe.begin(), passagierListe.end(), name) == passagierListe.end())
    {
        return 0.0;
    }

    double summe = 0.0;

    for (const auto& reise : reisen)
    {
        summe += reise->getPreis();
    }
    return summe;
}

double Reiseplan::berechneGesamtpreis() const
{
    double summe = 0.0;

    for (const auto& passagier : passagierListe)
    {
        summe += berechnePreisFuerPassagier(passagier);
    }
    return summe;
}

void Reiseplan::sortiereReisen()
{
    std::sort(reisen.begin(), reisen.end(), [](const std::unique_ptr<Drachenreise>& a, const std::unique_ptr<Drachenreise>& b) {
        return *a < *b;
    });
}

// Konvertierung unique_ptr in Rohzeiger Drachenreise*

std::vector<Drachenreise*> Reiseplan::getReisen() const {
    std::vector<Drachenreise*> rohzeiger; // ----- unique_ptr: erzeugt extern verwendbare Liste mit rohen Zeigern
    for (const auto& r : reisen) {
        rohzeiger.push_back(r.get());
    }
    return rohzeiger;
}

std::vector<Drachenreise*>& Reiseplan::getReiseabschnitte() {
    reisen_rohzeiger_cache.clear(); // unique_ptr: Cache wird neu aufgebaut
    for (auto& r : reisen) {
        reisen_rohzeiger_cache.push_back(r.get());
    }
    return reisen_rohzeiger_cache; // unique_ptr: Rückgabe von Zeigern
}

