#pragma once

#include <optional>
#include <domain/Vehicle.h>
#include <domain/ParkingSpot.h>

class ParkingSpotAllocationService {
public:
    std::optional<ParkingSpot> findSpot(VehicleType type);
    bool reserveSpot(const string& spotId);
};
