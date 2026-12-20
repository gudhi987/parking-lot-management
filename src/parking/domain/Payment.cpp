#include <domain/Payment.h>
#include <exceptions/ParkingExceptions.h>
#include <boost/uuid/uuid_io.hpp>
#include <boost/uuid/random_generator.hpp>
using namespace boost::uuids;

const std::set<std::string> Payment::currencyList={"INR", "USD", "EUR", "GBP"};

Payment::Payment(const std::string &paymentId, const std::string& sessionId, const PaymentStatus& status, const double& amount, const std::string& currency, const std::string& provider, std::optional<std::string>& providerTransactionId, const std::string& idempotencyKey, const TimePoint& createdAt, const TimePoint& updatedAt) : paymentId(paymentId), sessionId(sessionId), status(status), amount(amount), currency(currency), provider(provider), providerTransactionId(providerTransactionId), idempotencyKey(idempotencyKey), createdAt(createdAt), updatedAt(updatedAt) {
    if(paymentId.empty()) {
        throw invalid_argument("Payment Id cannot be empty!!!");
    }
    if(sessionId.empty()) {
        throw invalid_argument("Session Id cannot be empty!!!");
    }
    if(provider.empty()) {
        throw invalid_argument("Provider cannot be empty!!!");
    }
    if(idempotencyKey.empty()) {
        throw invalid_argument("Idempotency key cannot be empty!!!");
    }
    if(amount<0.0) { // Some business usecases can demand 0 price payments as well
        throw InvalidPaymentAmountException();
    }
    // Once we have currency enumeration list, we can add the validation to ensure the recieved currency matches with anyone of them.
    if(currencyList.find(currency)==currencyList.end()) {
        throw InvalidCurrencyException();
    }
    if(createdAt>updatedAt) {
        throw invalid_argument("Updation time cannot be earlier that the creation time!!!");
    }
}

Payment Payment::create(const std::string& sessionId, const double& amount, const std::string& currency, const std::string& provider, const std::string& idempotencyKey) {
    uuid paymentId=boost::uuids::random_generator()();
    TimePoint createdAt=std::chrono::system_clock::now();
    TimePoint updatedAt=createdAt;
    std::optional<std::string> providerTransactionId;
    PaymentStatus status=PaymentStatus::INITIATED;
    return Payment(to_string(paymentId), sessionId, status, amount, currency, provider, providerTransactionId, idempotencyKey, createdAt, updatedAt);
}

Payment Payment::reconstitute(const std::string &paymentId, const std::string& sessionId, const PaymentStatus& status, const double& amount, const std::string& currency, const std::string& provider, std::optional<std::string>& providerTransactionId, const std::string& idempotencyKey, const TimePoint& createdAt, const TimePoint& updatedAt) {
    return Payment(paymentId, sessionId, status, amount, currency, provider, providerTransactionId, idempotencyKey, createdAt, updatedAt);
}

void Payment::markPending() {
    // If it is in intialized state mark the payment as pending, or else already in a terminal state throw corresponding exception
    if(status==PaymentStatus::SUCCEEDED || status==PaymentStatus::FAILED) {
        throw PaymentAlreadyInTerminalState();
    }
    if(status==PaymentStatus::PENDING) {
        throw invalid_argument("Payment is already in pending state!!!");
    }
    updatedAt=std::chrono::system_clock::now();
    status=PaymentStatus::PENDING;
}

void Payment::markFailed() {
    // Initialization -> Failed is okay before Pending
    if(status==PaymentStatus::SUCCEEDED || status==PaymentStatus::FAILED) {
        throw PaymentAlreadyInTerminalState();
    }
    updatedAt=std::chrono::system_clock::now();
    status=PaymentStatus::FAILED;
}

void Payment::markSucceeded(const std::string& providerTransactionId) {
    if(status==PaymentStatus::FAILED || status==PaymentStatus::SUCCEEDED) {
        throw PaymentAlreadyInTerminalState();
    }
    if(providerTransactionId.empty()) {
        throw std::invalid_argument(
            "Provider transaction ID cannot be empty"
        );
    }
    if (status != PaymentStatus::PENDING) {
        throw InvalidPaymentStateTransitionException();
    }
    this->providerTransactionId=providerTransactionId;
    updatedAt=std::chrono::system_clock::now();
    status=PaymentStatus::SUCCEEDED;
}

PaymentStatus Payment::getStatus() const {
    return status;
}

std::string Payment::getCurrency() const {
    return currency;
}

std::pair<std::string, std::optional<std::string>> Payment::getProvider() const {
    return {provider, providerTransactionId};
}