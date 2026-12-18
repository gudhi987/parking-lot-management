#pragma once

#include <string>
using namespace std;

class ParkingFloor {
    string floorId;
    string floorNumber;
    string status;
public:
    ParkingFloor(string id, string number, string stat);
    const string& getFloorId() const;
    const string& getFloorNumber() const;
    const string& getStatus() const;
};