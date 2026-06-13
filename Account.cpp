#include "Account.h"

#include <chrono>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {

std::string todayDate() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t time = std::chrono::system_clock::to_time_t(now);
    std::tm tm = *std::localtime(&time);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d");
    return oss.str();
}

}  // namespace

Account::Account(const std::string& accountNo, const std::string& ownerName, double openingBalance)
    : accountNo(accountNo),
      ownerName(ownerName),
      dateOpened(todayDate()),
      balance(openingBalance) {
    if (openingBalance < 0) {
        throw std::invalid_argument("Opening balance cannot be negative.");
    }

    if (openingBalance > 0) {
        record(Transaction("OPENING", openingBalance, balance));
    }
}

void Account::deposit(double amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Deposit amount must be positive.");
    }

    balance += amount;
    record(Transaction("DEPOSIT", amount, balance));
}

void Account::deduct(double amount, const std::string& txType) {
    if (amount <= 0) {
        throw std::invalid_argument("Withdrawal amount must be positive.");
    }

    balance -= amount;
    record(Transaction(txType, -amount, balance));
}

double Account::getBalance() const {
    return balance;
}

void Account::record(const Transaction& entry) {
    history.push_back(entry);
}

std::vector<Transaction> Account::getHistory() const {
    return history;
}

void Account::relabelLastTransaction(const std::string& txType) {
    if (!history.empty()) {
        history.back().txType = txType;
    }
}

void Account::printStatement() const {
    std::cout << "\n==============================================================\n";
    std::cout << "  STATEMENT - Account " << accountNo << " (" << ownerName << ")\n";
    std::cout << "  Opened: " << dateOpened << "  |  Current Balance: "
              << std::fixed << std::setprecision(2) << getBalance() << "\n";
    std::cout << "==============================================================\n";
    std::cout << std::left << std::setw(17) << "Date"
              << " | " << std::setw(12) << "Type"
              << " | " << std::right << std::setw(10) << "Amount"
              << " | " << std::setw(10) << "Balance" << "\n";
    std::cout << "--------------------------------------------------------------\n";

    if (history.empty()) {
        std::cout << "  No transactions recorded.\n";
    } else {
        for (const Transaction& entry : history) {
            std::cout << "  " << entry.toString() << "\n";
        }
    }

    std::cout << "==============================================================\n\n";
}

std::string Account::accountType() const {
    return "Account";
}

std::string Account::toString() const {
    std::ostringstream oss;
    oss << "[" << accountNo << "] " << ownerName << " - "
        << accountType() << " - Balance: "
        << std::fixed << std::setprecision(2) << getBalance();
    return oss.str();
}
