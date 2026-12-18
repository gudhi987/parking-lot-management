#pragma once

#include <iostream>
#include <string>
#include <chrono>
#include <optional>

using namespace std;
using TimePoint = std::chrono::system_clock::time_point;
namespace chrono = std::chrono;

enum class SessionStatus {
    ACTIVE,
    COMPLETED
};

class ParkingSession {
    string sessionId;
    string credentialId;
    string vehicleId;
    string parkingSpotId;
    TimePoint entryTime;
    std::optional<TimePoint> exitTime;
    SessionStatus status;
    string vehicleLicensePlate;
public:
    ParkingSession(string sId, string cId, string vId, string spId, TimePoint entry, string vehicleLicensePlate);
    const string& getSessionId() const;
    const string& getCredentialId() const;
    const string& getVehicleId() const;
    const string& getParkingSpotId() const;
    const TimePoint& getEntryTime() const;
    std::optional<TimePoint> getExitTime() const;
    SessionStatus getStatus() const;
    void complete(TimePoint exitTime);
};