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

class InvalidPaymentAmountException : public exception {
public:
    virtual const char* what() const noexcept override {
        return "Invalid payment amount!!!";
    }
};

class InvalidCurrencyException : public exception {
public:
    virtual const char* what() const noexcept override {
        return "Invalid payment currency!!!";
    }
};

class PaymentAlreadyInTerminalState : public exception {
public:
    virtual const char* what() const noexcept override {
        return "Cannot modify payment state as it is already in termainl state!!!";
    }
};

class PaymentAlreadySucceeded : public PaymentAlreadyInTerminalState {
public:
    virtual const char* what() const noexcept override {
        return "Cannot modify payment that is already completed!!!";
    }
};

class PaymentAlreadyFailed : public PaymentAlreadyInTerminalState {
public:
    virtual const char* what() const noexcept override {
        return "Cannot modify payment that is already failed!!!";
    }
};

class InvalidPaymentStateTransitionException : public exception {
public:
    virtual const char* what() const noexcept override {
        return "Invalid state transition is not allowed!!!";
    }
};