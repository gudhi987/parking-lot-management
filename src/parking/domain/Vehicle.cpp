#include <domain/Vehicle.h>

Vehicle::Vehicle(string id, string plate, VehicleType type) : vehicleId(std::move(id)), licensePlate(std::move(plate)), type(type) {
    if(vehicleId.empty() || licensePlate.empty()) {
        throw invalid_argument("Vehicle ID and license plate cannot be empty.");
    }
}
const string& Vehicle::getVehicleId() const { return vehicleId; }
const string& Vehicle::getLicensePlate() const { return licensePlate; }
VehicleType Vehicle::getVehicleType() const { return type; }