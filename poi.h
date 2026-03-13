#ifndef POI_H
#define POI_H
#include <string>
#include <QString>
#include "json.hpp"

using json = nlohmann::json;

class POI
{
private:
    std::string name;
    std::string typ;
    double latitude;
    double longitude;

public:
    POI(std::string n, std::string t, double lat, double lon);
    POI(const json& j);
    std::string getName() const;
    std::string getTyp() const;
    double getLatitude() const;
    double getLongitude() const;

    QString getIconPfad() const;

    json to_JSON() const;
};

#endif // POI_H

