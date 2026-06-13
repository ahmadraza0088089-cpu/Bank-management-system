#pragma once

#include "Account.h"

class SavingsAccount : public Account {
public:
    static constexpr double MIN_BALANCE = 500.0;
    static constexpr double DEFAULT_INTEREST_RATE = 0.035;

    double interestRate;
    double minBalance;

    SavingsAccount(const std::string& accountNo,
                   const std::string& ownerName,
                   double openingBalance = 0.0,
                   double interestRate = DEFAULT_INTEREST_RATE,
                   double minBalance = MIN_BALANCE);

    void withdraw(double amount) override;
    double applyMonthlyInterest();
    std::string accountType() const override;
    std::string toString() const override;
};
