#pragma once

#include <optional>
#include <domain/Vehicle.h>
class VehicleRepository {
public:
    std::optional<Vehicle> getVehicle(const string& vehicleId) const {
        // get a db connection and retrieve the vehicle information if available and bind it to the vehicle object
    }
    ~VehicleRepository() = default;
};
