#include <services/ParkingAuthorizationService.h>

ParkingAuthorizationService::ParkingAuthorizationService(const ParkingAuthorizationRepository &authRepository) : authRepository(authRepository) {};
bool ParkingAuthorizationService::authorize(const string &credentialId) {
    // Check if the credential is valid, is it expired?
    // Say this service depends on the auth repository
    std::optional<ParkingCredential> credential=authRepository.getParkingCredential(credentialId);
    if(!credential.has_value()) {
        return false;
    }
    if(!credential.value().isWithinValidityPeriod(std::chrono::system_clock::now())) return false;
    return true;
}