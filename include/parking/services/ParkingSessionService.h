#pragma once

#include <iostream>
#include <string>
#include <chrono>
#include <memory>
#include <services/ParkingAuthorizationService.h>
#include <services/ParkingSpotAllocationService.h>
#include <repositories/ParkingSessionRepository.h>
#include <repositories/VehicleRepository.h>
#include <exceptions/ParkingExceptions.h>
#include <infrastructure/IUnitOfWork.h>
#include <boost/uuid/uuid.hpp>
#include <boost/uuid/generators.hpp>
#include <boost/uuid/random_generator.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/uuid/uuid_io.hpp>

using namespace std;
using namespace boost::uuids;
using TimePoint = std::chrono::system_clock::time_point;
namespace chrono = std::chrono;

class ParkingSessionService {
    ParkingAuthorizationService authorizationService;
    ParkingSpotAllocationService spotAllocationService;
    ParkingSessionRepository sessionRepository;
    VehicleRepository vehicleRepository;
    unique_ptr<IUnitOfWork> unitOfWork;
public:
    ParkingSessionService(const ParkingAuthorizationService& authorizationService, const ParkingSpotAllocationService &spotAllocationService, const ParkingSessionRepository& sessionRepository, const VehicleRepository& vehicleRepository, unique_ptr<IUnitOfWork> unitOfWork);
    void create(const string &vehicleId, const string &credentialId);
    void complete(const string &sessionId);
};
