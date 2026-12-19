#pragma once

#include <exception>
using namespace std;

class InvalidCredentialException : public exception {
public:
    virtual const char* what() const noexcept override {
        return "User credential is expired!!!";
    }
};

class VehicleNotFoundException : public exception {
public:
    virtual const char* what() const noexcept override {
        return "Vehicle is not found!!!";
    }
};

class UnableToAllocateParkingSpot : public exception {
public:
    virtual const char* what() const noexcept {
        return "unable to allocate a parking spot!!!";
    }
};

class ParkingSessionNotFoundException : public exception {
public:
    virtual const char* what() const noexcept override {
        return "ParkingSession is not found!!!";
    }
};
