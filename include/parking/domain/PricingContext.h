#pragma once

#include <chrono>
#include <domain/Vehicle.h>
using TimePoint = std::chrono::system_clock::time_point;

struct PricingContext {
    VehicleType vehicleType;
    TimePoint entryTime;
    TimePoint exitTime;
};