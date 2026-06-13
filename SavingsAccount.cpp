#include "SavingsAccount.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

SavingsAccount::SavingsAccount(const std::string& accountNo,
                               const std::string& ownerName,
                               double openingBalance,
                               double interestRate,
                               double minBalance)
    : Account(accountNo, ownerName, openingBalance),
      interestRate(interestRate),
      minBalance(minBalance) {
    if (openingBalance < minBalance) {
        throw std::invalid_argument(
            "Opening balance must be at least " + std::to_string(minBalance) + " for Savings.");
    }
}

void SavingsAccount::withdraw(double amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Withdrawal amount must be positive.");
    }

    if (getBalance() - amount < minBalance) {
        throw std::invalid_argument(
            "Cannot go below minimum balance of " + std::to_string(minBalance) + ".");
    }

    deduct(amount);
}

double SavingsAccount::applyMonthlyInterest() {
    const double monthlyRate = interestRate / 12.0;
    const double interest = std::round(getBalance() * monthlyRate * 100.0) / 100.0;

    if (interest > 0) {
        deposit(interest);
        relabelLastTransaction("INTEREST");
    }

    return interest;
}

std::string SavingsAccount::accountType() const {
    return "Savings";
}

std::string SavingsAccount::toString() const {
    std::ostringstream oss;
    oss << "[" << accountNo << "] " << ownerName << " - Savings "
        << "(min " << std::fixed << std::setprecision(2) << minBalance
        << ", rate " << std::setprecision(1) << (interestRate * 100.0) << "%) - Balance: "
        << std::setprecision(2) << getBalance();
    return oss.str();
}
