#include <iostream>
#include <domain/ParkingFacility.h>

ParkingFacility::ParkingFacility(string id, string n, string loc, string stat) : facilityId(std::move(id)), name(std::move(n)), location(std::move(loc)), status(std::move(stat)) {
    if(facilityId.empty() || name.empty() || location.empty() || status.empty()) {
        throw invalid_argument("All fields for ParkingFacility cannot be empty.");
    }
}

const string& ParkingFacility::getFacilityId() const { return facilityId; }

const string& ParkingFacility::getName() const { return name; }

const string& ParkingFacility::getLocation() const { return location; }

const string& ParkingFacility::getStatus() const { return status; }