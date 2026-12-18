#pragma once

#include <string>
#include <chrono>

using namespace std;
using TimePoint = std::chrono::system_clock::time_point;
namespace chrono = std::chrono;

enum class CredentialType {
    RFID,
    QRCode,
    DigitalPass
};

class ParkingCredential {
    string credentialId;
    CredentialType type;
    bool active;
    TimePoint validFrom;
    TimePoint validUntil;
    string userId;
public:
    ParkingCredential(string id, string uId, CredentialType credType, TimePoint from, TimePoint to) {}
    const string& getCredentialId() const;
    const string& getUserId() const;
    CredentialType getCredentialType() const;
    bool isActive() const;
    bool activate() { 
        if(active) {
            return false; // Credential is already active, return false to indicate no change
        }
        active = true; 
        return true; // Return true to indicate successful activation
    }
    bool deactivate() { 
        if(!active) {
            return false; // Credential is already inactive, return false to indicate no change
        }
        active = false; 
        return true; // Return true to indicate successful deactivation 
    }
    bool isWithinValidityPeriod(TimePoint now) const;
    bool canAuthorizeEntry(TimePoint now) const;
};
