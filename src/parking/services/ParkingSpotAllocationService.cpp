#include <services/ParkingSpotAllocationService.h>

std::optional<ParkingSpot> ParkingSpotAllocationService::findSpot(VehicleType type) {
    // Iterate through the available spots and check the suitable spot for given vehicle type
    // Ideally a db operation which checks for suitable spot for the given vehicle type in a parking facility
}

bool ParkingSpotAllocationService::reserveSpot(const string& spotId) {
    // Atomically reserve if still available
}