#pragma once

class IUnitOfWork {
public:
    virtual void begin() = 0;
    virtual void commit() = 0;
    virtual void rollback() = 0;
    virtual ~IUnitOfWork() = default;
};