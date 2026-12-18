#pragma once

#include <iostream>
#include <string>
using namespace std;

class ParkingSpot {
    string spotId;
    string size;
    string status;
    string allowedVehicleTypes;
public:
    ParkingSpot(string id, string sz, string stat, string allowedTypes) ;
    const string& getSpotId() const;
    const string& getSize() const;
    const string& getStatus() const;
    const string& getAllowedVehicleTypes() const;
};