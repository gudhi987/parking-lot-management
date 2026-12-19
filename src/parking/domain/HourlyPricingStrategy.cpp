#include <domain/HourlyPricingStrategy.h>

#include <stdexcept>
#include <cstdint>


double HourlyPricingStrategy::calculate(const PricingContext& context) const {
    if(context.entryTime>context.exitTime) {
        throw invalid_argument("Exit time cannot be before entry time!!!");
    }
    auto diff=std::chrono::duration_cast<std::chrono::seconds> (context.exitTime - context.entryTime);

    const int64_t durationSeconds=diff.count();
    if(durationSeconds<0) {
        throw std::invalid_argument("Parking duration cannot be negative!!");
    }

    const int64_t totalHours =
        durationSeconds / 3600 +
        (durationSeconds % 3600 != 0);

    double hourlyPrice;
    switch(context.vehicleType) {
        case VehicleType::Car:
            hourlyPrice=1.0;
            break;
        case VehicleType::Motorcycle:
            hourlyPrice=0.5;
            break;
        case VehicleType::Truck:
            hourlyPrice=1.5;
            break;
        default:
            throw std::invalid_argument("Invalid vehicle type!!!");
    }
    
    return totalHours*hourlyPrice;
}