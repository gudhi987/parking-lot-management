#pragma once

#include <string>
#include <optional>
#include <set>
#include <chrono>
using TimePoint=std::chrono::system_clock::time_point;

enum class PaymentStatus {
    INITIATED,
    PENDING,
    SUCCEEDED,
    FAILED
};

class Payment {
    std::string paymentId;
    std::string sessionId;
    PaymentStatus status;
    double amount;
    std::string currency;
    std::string provider;
    std::optional<std::string> providerTransactionId;
    std::string idempotencyKey;
    TimePoint createdAt;
    TimePoint updatedAt;
    static const std::set<std::string> currencyList;
    Payment(const std::string &paymentId, const std::string& sessionId, const PaymentStatus& status, const double& amount, const std::string& currency, const std::string& provider, std::optional<std::string>& providerTransactionId, const std::string& idempotencyKey, const TimePoint& createdAt, const TimePoint& updatedAt);
public:
    static Payment create(const std::string& sessionId, const double& amount, const std::string& currency, const std::string& provider, const std::string& idempotencyKey);
    static Payment reconstitute(const std::string &paymentId, const std::string& sessionId, const PaymentStatus& status, const double& amount, const std::string& currency, const std::string& provider, std::optional<std::string>& providerTransactionId, const std::string& idempotencyKey, const TimePoint& createdAt, const TimePoint& updatedAt);
    void markPending();
    void markFailed();
    void markSucceeded(const std::string& providerTransactionId);
    PaymentStatus getStatus() const;
    std::string getCurrency() const;
    std::pair<std::string, std::optional<std::string>> getProvider() const;
};