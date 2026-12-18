#pragma once

#include <string>
#include <repositories/ParkingAuthorizationRepository.h>

class ParkingAuthorizationService {
    ParkingAuthorizationRepository authRepository;
public:
    ParkingAuthorizationService(const ParkingAuthorizationRepository &authRepository);
    bool authorize(const string &credentialId);
};
