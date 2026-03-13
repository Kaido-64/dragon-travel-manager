#ifndef FILMSTUDIO_H
#define FILMSTUDIO_H

#include "drache.h"
#include <string>
#include "poi.h"

struct ReiseInfo
{
    int nummer;
    std::string name;
    std::string beginn;
    std::string ende;
    double preis;
};

class Filmstudio {
public:

    Filmstudio();
    ~Filmstudio();

    void einlesenJSON(const std::string& filename);
    void speichernJSON(const std::string& filename);

    Drache* sucheDrache(const std::string& name);
    void addDrache(Drache* d);

    // --------- getter ---------
    vector<Drache*>& getDrachenListe();
    Drachenreise* getDrachenreise(const int reiseNr);  // war getDrachenflug
    bool loescheDrache(string name);

    std::vector<ReiseInfo> findeReiseplaeneAlsPlayer(const std::string& name) const;
    std::vector<ReiseInfo> findeReiseplaeneAlsPassagier(const std::string& name) const;

    Reiseplan* findeReiseplan(int nummer);

    std::map<std::string, POI *>& getPoiMap();

    void einlesenPOIDatei(const std::string& filename);

    void speichernPOIDatei(const std::string& filename);

private:
    vector<Drache*> drachenListe;
    std::map<std::string, POI*> poiMap;
};

#endif // FILMSTUDIO_H


