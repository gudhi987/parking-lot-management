#pragma once

#include <optional>
#include <domain/ParkingCredential.h>

class ParkingAuthorizationRepository {
public:
    std::optional<ParkingCredential> getParkingCredential(const string &credentialId) {
        // get the db connection, fetch/look for the credential in the db
        // If it is available pack that info into the parking credential object        
    }
};
