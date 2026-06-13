#pragma once

#include "Account.h"

class CurrentAccount : public Account {
public:
    static constexpr double DEFAULT_OVERDRAFT_LIMIT = 2000.0;

    double overdraftLimit;

    CurrentAccount(const std::string& accountNo,
                   const std::string& ownerName,
                   double openingBalance = 0.0,
                   double overdraftLimit = DEFAULT_OVERDRAFT_LIMIT);

    void withdraw(double amount) override;
    double getOverdraftUsed() const;
    double getAvailableOverdraft() const;
    std::string accountType() const override;
    std::string toString() const override;
};
