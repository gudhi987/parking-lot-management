#include <services/ParkingSessionService.h>

ParkingSessionService::ParkingSessionService(const ParkingAuthorizationService& authorizationService, const ParkingSpotAllocationService &spotAllocationService, const ParkingSessionRepository& sessionRepository, const VehicleRepository& vehicleRepository, unique_ptr<IUnitOfWork> unitOfWork) : authorizationService(authorizationService), spotAllocationService(spotAllocationService), sessionRepository(sessionRepository), vehicleRepository(vehicleRepository), unitOfWork(std::move(unitOfWork)) {}

void ParkingSessionService::create(const string &vehicleId, const string &credentialId) {
    try {
        unitOfWork->begin();
        // Authorize if credential is valid using authorization service
        bool isAuthorized=authorizationService.authorize(credentialId);
        if(!isAuthorized) {
            throw InvalidCredentialException();
        }
        // Get the corresponding vehicle details
        std::optional<Vehicle> vehicle=vehicleRepository.getVehicle(vehicleId);
        if(!vehicle.has_value()) {
            throw VehicleNotFoundException();
        }
        // Check if any parking spot is available for the vehicle type provided using spot allocation service
        int MAX_RESERVATION_RETRIES=3;
        bool isReservationSuccessful=false;
        std::optional<ParkingSpot> parkingSpot;
        while(MAX_RESERVATION_RETRIES) {
            // try to find and reserve
            parkingSpot=spotAllocationService.findSpot(vehicle.value().getVehicleType());
            if(!parkingSpot.has_value()) {
                throw UnableToAllocateParkingSpot();
            }
            isReservationSuccessful=spotAllocationService.reserveSpot(parkingSpot->getSpotId());
            if(!isReservationSuccessful) {
                // retry one more attempt to find and reserve a spot
                MAX_RESERVATION_RETRIES--;
                continue;
            }
            // break on successful reservation
            break;
        }
        if(!isReservationSuccessful) {
            throw UnableToAllocateParkingSpot();
        }
        // Reserve the spot and create the session. But ensure the above two stages, checking the availability and reserving has to be atomic.
        // Session creation and persistance
        uuid sessionId=boost::uuids::random_generator()();
        TimePoint entryTime=std::chrono::system_clock::now();
        ParkingSession session=ParkingSession(
            to_string(sessionId),
            credentialId,
            vehicleId,
            parkingSpot.value().getSpotId(),
            entryTime,
            vehicle.value().getLicensePlate()
        );
        // Persist the session to the db
        sessionRepository.save(session);
        // Commit the transaction
        unitOfWork->commit();
    }
    catch(exception &ex) {
        unitOfWork->rollback();
        throw;
    }
}
void ParkingSessionService::complete(const string &sessionId) {
    // Price calculation

    // Payment Processing with retries

    // Releasing the parkingspot, Marking the session as completed, ensure that the payment completion + spot release + marking session as completed should be atomic as well.

}