#pragma once

#include "Account.h"

#include <map>
#include <memory>
#include <string>
#include <vector>

class Bank {
public:
    explicit Bank(const std::string& name = "Demo Bank");

    Account* createAccount(const std::string& accountType,
                           const std::string& ownerName,
                           double openingBalance = 0.0,
                           double interestRate = -1.0,
                           double minBalance = -1.0,
                           double overdraftLimit = -1.0);

    Account* findAccount(const std::string& accountNo);
    const Account* findAccount(const std::string& accountNo) const;

    void transfer(const std::string& fromNo, const std::string& toNo, double amount);
    std::map<std::string, double> applyMonthlyInterestToAllSavings();
    void listAll() const;

    const std::vector<std::unique_ptr<Account>>& getAccounts() const;

    std::string name;

private:
    std::vector<std::unique_ptr<Account>> accounts;
    int nextAccountId;

    std::string generateAccountNo();
};
