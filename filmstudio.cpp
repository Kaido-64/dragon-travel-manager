#include "filmstudio.h"
#include "drachenart.h"
#include <fstream>
#include <QMessageBox>
#include <QString>

using namespace std;

Filmstudio::Filmstudio() {}

Filmstudio::~Filmstudio() {
    for (auto d : drachenListe)
        delete d;
    drachenListe.clear();

    //Für POIs Aufgabe 13c
    for (auto& [key, poi] : poiMap)
        delete poi;
    poiMap.clear();
}


Drache* Filmstudio::sucheDrache(const string& name) {
    for (auto d : drachenListe) {
        if (d->getDrachenName() == name) {
            return d;
        }
    }
    return nullptr;
}

vector<Drache*>& Filmstudio::getDrachenListe() {
    return drachenListe;
}

Drachenreise* Filmstudio::getDrachenreise(const int reiseNr) {
    for (Drache* d : drachenListe) {
        for (Reiseplan* plan : d->getReiseplaene()) {
            for (Drachenreise* r : plan->getReiseabschnitte()) {
                if (r->getReiseNummer() == reiseNr) {
                    return r;
                }
            }
        }
    }
    return nullptr;
}

bool Filmstudio::loescheDrache(string name)
{
    for (auto it = drachenListe.begin(); it != drachenListe.end(); ++it)
    {
        if ((*it)->getDrachenName() == name)
        {
            delete *it;
            drachenListe.erase(it);
            return true;
        }
    }
    return false;
}

std::vector<ReiseInfo> Filmstudio::findeReiseplaeneAlsPlayer(const string &name) const
{
    std::vector<ReiseInfo> ergebnis;

    for (Drache* drache : drachenListe)
    {
        if (drache->getMeinPlayer() == name)
        {
            for (Reiseplan* plan : drache->getReiseplaene())
            {
                ReiseInfo info;
                info.nummer = plan->getReiseplanNummer();
                info.name = plan->getName();
                info.beginn = plan->getStartOrt();
                info.ende = plan->getZielOrt();
                info.preis = plan->berechneGesamtpreis();
                ergebnis.push_back(info);
            }
        }
    }
    return ergebnis;
}

std::vector<ReiseInfo> Filmstudio::findeReiseplaeneAlsPassagier(const string &name) const
{
    std::vector<ReiseInfo> ergebnis;

    for (Drache* drache : drachenListe)
    {
        for (Reiseplan* plan : drache->getReiseplaene())
        {
            for (const std::string& passagier : plan->getPassagierListe())
            {
                if (passagier == name)
                {
                    ReiseInfo info;
                    info.nummer = plan->getReiseplanNummer();
                    info.name = plan->getName();
                    info.beginn = plan->getStartOrt();
                    info.ende = plan->getZielOrt();
                    info.preis = plan->berechnePreisFuerPassagier(name);
                    ergebnis.push_back(info);
                    break;
                }
            }
        }
    }
    return ergebnis;
}

Reiseplan* Filmstudio::findeReiseplan(int nummer)
{
    for (Drache* d : drachenListe)
    {
        for (Reiseplan* reise : d->getReiseplaene())
        {
            if (reise->getReiseplanNummer() == nummer)
            {
                return reise;
            }
        }
    }
    return nullptr;
}

std::map<std::string, POI *>& Filmstudio::getPoiMap()
{
    return poiMap;
}

void Filmstudio::einlesenPOIDatei(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::ios_base::failure("Konnte Datei nicht öffnen: " + filename);
        return;
    }

    json j;
    file >> j;

    // Datei hat außen ein Array mit einem Objekt
    if (!j.is_array() || j.empty() || !j[0].is_object()) {
        throw std::runtime_error("POI-Datei hat unerwartetes Format");
    }

    const auto& poiObj = j[0];  // Zugriff auf das einzige große Objekt im Array

    // Alte POIs löschen
    for (auto& [key, poi] : poiMap) {
        delete poi;
    }
    poiMap.clear();

    // Neue POIs einlesen
    for (const auto& [key, value] : poiObj.items()) {
        POI* poi = new POI(value);
        poiMap[key] = poi;
    }
}


void Filmstudio::speichernPOIDatei(const string &filename)
{
    json j;
    for (const auto& [key, poi] : poiMap)
    {
        j[key] = poi->to_JSON();
    }

    std::ofstream file(filename);
    if (!file.is_open())
    {
        QMessageBox::critical(nullptr, "Fehler", "Konnte Datei " + QString::fromStdString(filename) + " nicht öffnen!");
        return;
    }

    file << j.dump(4);
    file.close();

    if (!file)
    {
        QMessageBox::critical(nullptr, "Fehler", "Konnte nicht in Datei " + QString::fromStdString(filename) + " schreiben!");
    }
}

void Filmstudio::addDrache(Drache* d) {
    drachenListe.push_back(d);
}


void Filmstudio::einlesenJSON(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        throw std::ios_base::failure("Konnte Datei nicht öffnen: " + filename);
        return;
    }

    json j;
    file >> j;

    for (auto& dracheJson : j) {
        string art = dracheJson["drachenArt"];
        Drache* d = nullptr;

        if (art == "Nachtschatten")
            d = new Nachtschatten(dracheJson);
        else if (art == "Tagschatten")
            d = new Tagschatten(dracheJson);
        else if (art == "ToedlicherNadder")
            d = new ToedlicherNadder(dracheJson);
        else if (art == "Skrill")
            d = new Skrill(dracheJson);
        else {
            throw std::runtime_error("Unbekannte Drachenart: " + art);
            continue;
        }

        drachenListe.push_back(d);

        for (Drache* d : drachenListe)
        {
            for (Reiseplan* r : d->getReiseplaene())
            {
                r->aktualisiereZeitraum();
            }
        }
    }
}

void Filmstudio::speichernJSON(const std::string& filename) {
    json j;

    for (auto d : drachenListe) {
        j.push_back(d->to_json());
    }

    std::ofstream file(filename);
    if (!file.is_open()) {
        QMessageBox::critical(nullptr, "Fehler", "Konnte Datei " + QString::fromStdString(filename) + " nicht öffnen!");
    }

    file << j.dump(4);
    file.close();

    if (!file) {
        QMessageBox::critical(nullptr, "Fehler", "Konnte nicht in Datei " + QString::fromStdString(filename) + " schreiben!");
    }
}

