#include <services/ParkingFeeCalculationService.h>
#include <exceptions/ParkingExceptions.h>

ParkingFeeCalculationService::ParkingFeeCalculationService(const ParkingSessionRepository& sessionRepository, const VehicleRepository& vehicleRepository, unique_ptr<IPricingStrategy> pricingStrategy) : sessionRepository(sessionRepository), vehicleRepository(vehicleRepository), pricingStrategy(std::move(pricingStrategy)) {}

double ParkingFeeCalculationService::calculate(const string& sessionId, const TimePoint& exitTime) const {
    // Get the session information from the session repostiory
    std::optional<ParkingSession> session=sessionRepository.getSession(sessionId);
    if(!session.has_value()) {
        throw ParkingSessionNotFoundException();
    }

    const string vehcileId=session.value().getVehicleId();
    std::optional<Vehicle> vehicle=vehicleRepository.getVehicle(vehcileId);
    if(!vehicle.has_value()) {
        throw VehicleNotFoundException();
    }

    // Create the pricing context
    PricingContext pricingContext={
        vehicle.value().getVehicleType(),
        session.value().getEntryTime(),
        exitTime
    };

    double totalPrice=pricingStrategy->calculate(pricingContext);
    return totalPrice;
}