#include "CurrentAccount.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

CurrentAccount::CurrentAccount(const std::string& accountNo,
                               const std::string& ownerName,
                               double openingBalance,
                               double overdraftLimit)
    : Account(accountNo, ownerName, openingBalance), overdraftLimit(overdraftLimit) {}

void CurrentAccount::withdraw(double amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Withdrawal amount must be positive.");
    }

    const double balanceAfter = getBalance() - amount;
    const double overdraftUsed = std::abs(std::min(balanceAfter, 0.0));

    if (overdraftUsed > overdraftLimit) {
        std::ostringstream oss;
        oss << "Overdraft limit exceeded. Limit: " << std::fixed << std::setprecision(2)
            << overdraftLimit << ", requested overdraft: " << overdraftUsed << ".";
        throw std::invalid_argument(oss.str());
    }

    deduct(amount);
}

double CurrentAccount::getOverdraftUsed() const {
    return std::abs(std::min(getBalance(), 0.0));
}

double CurrentAccount::getAvailableOverdraft() const {
    return overdraftLimit - getOverdraftUsed();
}

std::string CurrentAccount::accountType() const {
    return "Current";
}

std::string CurrentAccount::toString() const {
    const double overdraft = getOverdraftUsed();
    std::ostringstream oss;
    oss << "[" << accountNo << "] " << ownerName << " - Current "
        << "(overdraft limit " << std::fixed << std::setprecision(2) << overdraftLimit
        << ", used " << overdraft << ") - Balance: "
        << std::setprecision(2) << getBalance();
    return oss.str();
}
