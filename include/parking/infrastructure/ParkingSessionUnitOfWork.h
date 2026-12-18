#pragma once

#include <infrastructure/IUnitOfWork.h>

class ParkingSessionUnitOfWork : public IUnitOfWork {
public:
    virtual void begin() override {
        // Acquire a db connection, transaction
        // Ensure all the individual operations are performed using the same connection
        // commit ensures the changes are made persistant
        // rollback ensures the changes are reverted to the intial state
    }
    virtual void commit() override {
        // Commit the db changes made via the transaction
    }
    virtual void rollback() override {
        // rollback the db changes made via the transaction
    }
};