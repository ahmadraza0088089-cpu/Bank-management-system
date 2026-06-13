#pragma once

#include "Transaction.h"

#include <string>
#include <vector>

class Account {
public:
    std::string accountNo;
    std::string ownerName;
    std::string dateOpened;

    Account(const std::string& accountNo, const std::string& ownerName, double openingBalance = 0.0);
    virtual ~Account() = default;

    void deposit(double amount);
    double getBalance() const;
    std::vector<Transaction> getHistory() const;
    void printStatement() const;
    void relabelLastTransaction(const std::string& txType);

    virtual void withdraw(double amount) = 0;
    virtual std::string accountType() const;
    virtual std::string toString() const;

protected:
    void deduct(double amount, const std::string& txType = "WITHDRAW");
    void record(const Transaction& entry);

private:
    double balance;
    std::vector<Transaction> history;
};
