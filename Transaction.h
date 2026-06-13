#pragma once

#include <chrono>
#include <string>

class Transaction {
public:
    std::string txType;
    double amount;
    double balanceAfter;
    std::chrono::system_clock::time_point date;

    Transaction(const std::string& type, double amt, double balanceAfter);

    std::string toString() const;
};
