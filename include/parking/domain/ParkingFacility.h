#pragma once

#include <string>
using namespace std;

class ParkingFacility {
    std::string facilityId;
    std::string name;
    std::string location;
    std::string status;
public:
    ParkingFacility(std::string id, std::string n, std::string loc, std::string stat);
    const std::string& getFacilityId() const;
    const std::string& getName() const;
    const std::string& getLocation() const;
    const std::string& getStatus() const;
};