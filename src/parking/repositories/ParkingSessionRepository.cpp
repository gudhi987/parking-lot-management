#include <repositories/ParkingSessionRepository.h>

std::optional<ParkingSession> ParkingSessionRepository::getSession(const string& sessionId) const {
    // Fetch the corresponding session details from db
}

void ParkingSessionRepository::save(const ParkingSession & session) {
    // save the session to the db
}