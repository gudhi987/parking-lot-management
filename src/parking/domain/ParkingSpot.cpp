#include <domain/ParkingSpot.h>

ParkingSpot::ParkingSpot(string id, string sz, string stat, string allowedTypes) : spotId(std::move(id)), size(std::move(sz)), status(std::move(stat)), allowedVehicleTypes(std::move(allowedTypes)) {
    if(spotId.empty() || size.empty() || status.empty() || allowedVehicleTypes.empty()) {
        throw invalid_argument("All fields for ParkingSpot cannot be empty.");
    }
}
const string& ParkingSpot::getSpotId() const { return spotId; }
const string& ParkingSpot::getSize() const { return size; }
const string& ParkingSpot::getStatus() const { return status; }
const string& ParkingSpot::getAllowedVehicleTypes() const { return allowedVehicleTypes; }