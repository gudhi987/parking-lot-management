#include <domain/ParkingSession.h>

ParkingSession::ParkingSession(string sId, string cId, string vId, string spId, TimePoint entry, string vehicleLicensePlate) : sessionId(std::move(sId)), credentialId(std::move(cId)), vehicleId(std::move(vId)), parkingSpotId(std::move(spId)), entryTime(entry), vehicleLicensePlate(std::move(vehicleLicensePlate)), status(SessionStatus::ACTIVE) {
    if(sessionId.empty() || credentialId.empty() || vehicleId.empty() || parkingSpotId.empty() || this->vehicleLicensePlate.empty()) {
        throw invalid_argument("All fields for Parkingsession cannot be empty.");
    }
}
const string& ParkingSession::getSessionId() const { return sessionId; }
const string& ParkingSession::getCredentialId() const { return credentialId; }
const string& ParkingSession::getVehicleId() const { return vehicleId; }
const string& ParkingSession::getParkingSpotId() const { return parkingSpotId; }
const TimePoint& ParkingSession::getEntryTime() const { return entryTime; }
std::optional<TimePoint> ParkingSession::getExitTime() const { return exitTime; }
SessionStatus ParkingSession::getStatus() const { return status; }
void ParkingSession::complete(TimePoint exitTime) {
    if(status==SessionStatus::COMPLETED) return ;
    if(exitTime<=entryTime) {
        throw invalid_argument("Exit time cannot be before entry time.");
    }
    this->exitTime=exitTime;
    status=SessionStatus::COMPLETED;
}