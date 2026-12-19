#pragma once

#include <domain/IPricingStrategy.h>

class HourlyPricingStrategy : public IPricingStrategy {
public:
    virtual double calculate(const PricingContext& context) const override;
};