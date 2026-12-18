#include <domain/ParkingCredential.h>

ParkingCredential::ParkingCredential(string id, string uId, CredentialType credType, TimePoint from, TimePoint to) : credentialId(std::move(id)), userId(std::move(uId)), type(credType), active(true), validFrom(from), validUntil(to) {
    if(credentialId.empty() || userId.empty()) {
        throw invalid_argument("Credential ID and User ID cannot be empty.");
    }
    if(validFrom>=validUntil) {
        throw invalid_argument("ValidUntil cannont be before ValidFrom");
    }
}

const string& ParkingCredential::getCredentialId() const { return credentialId; }

const string& ParkingCredential::getUserId() const { return userId; }

CredentialType ParkingCredential::getCredentialType() const { return type; }

bool ParkingCredential::isActive() const { return active; }

bool ParkingCredential::activate() { 
    if(active) {
        return false; // Credential is already active, return false to indicate no change
    }
    active = true; 
    return true; // Return true to indicate successful activation
}

bool ParkingCredential::deactivate() { 
    if(!active) {
        return false; // Credential is already inactive, return false to indicate no change
    }
    active = false; 
    return true; // Return true to indicate successful deactivation 
}

bool ParkingCredential::isWithinValidityPeriod(TimePoint now) const {
    if(validFrom<=now && validUntil>now) return true;
    return false;
}

bool ParkingCredential::canAuthorizeEntry(TimePoint now) const {
    return isActive() && isWithinValidityPeriod(now);
}