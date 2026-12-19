#pragma once

#include <domain/ParkingSession.h>

class ParkingSessionRepository {
public:
    std::optional<ParkingSession> getSession(const string& sessionId) const;
    void save(const ParkingSession &session);
};