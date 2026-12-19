#pragma once

#include <domain/PricingContext.h>

class IPricingStrategy {
public:
    virtual double calculate(const PricingContext& context) const=0;
    virtual ~IPricingStrategy() = default;
};