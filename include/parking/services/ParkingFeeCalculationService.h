#pragma once

#include <repositories/ParkingSessionRepository.h>
#include <repositories/VehicleRepository.h>
#include <domain/IPricingStrategy.h>
#include <memory>

class ParkingFeeCalculationService {
    ParkingSessionRepository sessionRepository;
    VehicleRepository vehicleRepository;
    unique_ptr<IPricingStrategy> pricingStrategy;
public:
    ParkingFeeCalculationService(const ParkingSessionRepository& sessionRepository, const VehicleRepository& vehicleRepository , unique_ptr<IPricingStrategy> pricingStrategy);
    double calculate(const string& sessionId, const TimePoint& exitTime) const;
};