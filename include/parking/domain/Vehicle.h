#pragma once

#include <iostream>
#include <string>
using namespace std;

enum class VehicleType {
    Car,
    Motorcycle,
    Truck
};

class Vehicle {
    string vehicleId;
    string licensePlate;
    VehicleType type;
public:
    Vehicle(string id, string plate, VehicleType type);
    const string& getVehicleId() const;
    const string& getLicensePlate() const;
    VehicleType getVehicleType() const;
};