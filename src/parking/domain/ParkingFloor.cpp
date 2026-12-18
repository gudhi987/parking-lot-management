#include <iostream>
#include <domain/ParkingFloor.h>

ParkingFloor::ParkingFloor(string id, string number, string stat) : floorId(std::move(id)), floorNumber(std::move(number)), status(std::move(stat)) {
    if(floorId.empty() || floorNumber.empty() || status.empty()) {
        throw invalid_argument("All fields for ParkingFloor cannot be empty.");
    }
}
const string& ParkingFloor::getFloorId() const { return floorId; }
const string& ParkingFloor::getFloorNumber() const { return floorNumber; }
const string& ParkingFloor::getStatus() const { return status; }