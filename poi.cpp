#include "poi.h"

POI::POI(std::string n, std::string t, double lat, double lon)
    : name(n), typ(t), latitude(lat), longitude(lon) {}

POI::POI(const json &j)
{
    name = j.at("name").get<std::string>();
    typ = j.at("typ").get<std::string>();
    latitude = j.at("latitude").get<double>();
    longitude = j.at("longitude").get<double>();
}

std::string POI::getName() const
{
    return name;
}

std::string POI::getTyp() const
{
    return typ;
}

double POI::getLatitude() const
{
    return latitude;
}

double POI::getLongitude() const
{
    return longitude;
}

// Icon-Pfad anhand des Typs bestimmen
QString POI::getIconPfad() const {
    QString typ = QString::fromStdString(getTyp()).toLower();

    if (typ == "höhle")
        return ":/icons/hoehle.svg";
    else if (typ == "baumkrone")
        return ":/icons/baumkrone.svg";
    else if (typ == "bergplateau")
        return ":/icons/bergplateau.svg";
    else if (typ == "dragon")
        return ":/icons/dragon.svg";
    else
        return ":/icons/poi.svg";  // Fallback
}

json POI::to_JSON() const
{
    json j;

    j["name"] = name;
    j["typ"] = typ;
    j["latitude"] = latitude;
    j["longitude"] = longitude;
    return j;
}

