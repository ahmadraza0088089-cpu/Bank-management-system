#include "Bank.h"

#include "CurrentAccount.h"
#include "SavingsAccount.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {

std::string trim(const std::string& value) {
    const auto start = value.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    const auto end = value.find_last_not_of(" \t\r\n");
    return value.substr(start, end - start + 1);
}

std::string toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return value;
}

}  // namespace

Bank::Bank(const std::string& name) : name(name), nextAccountId(1001) {}

std::string Bank::generateAccountNo() {
    std::ostringstream oss;
    oss << "ACC" << nextAccountId++;
    return oss.str();
}

Account* Bank::createAccount(const std::string& accountType,
                             const std::string& ownerName,
                             double openingBalance,
                             double interestRate,
                             double minBalance,
                             double overdraftLimit) {
    const std::string owner = trim(ownerName);
    if (owner.empty()) {
        throw std::invalid_argument("Owner name is required.");
    }

    const std::string type = toLower(trim(accountType));
    const std::string accountNo = generateAccountNo();
    std::unique_ptr<Account> account;

    if (type == "savings") {
        const double rate =
            interestRate < 0 ? SavingsAccount::DEFAULT_INTEREST_RATE : interestRate;
        const double minimum =
            minBalance < 0 ? SavingsAccount::MIN_BALANCE : minBalance;
        account = std::make_unique<SavingsAccount>(
            accountNo, owner, openingBalance, rate, minimum);
    } else if (type == "current") {
        const double limit =
            overdraftLimit < 0 ? CurrentAccount::DEFAULT_OVERDRAFT_LIMIT : overdraftLimit;
        account = std::make_unique<CurrentAccount>(
            accountNo, owner, openingBalance, limit);
    } else {
        throw std::invalid_argument("Account type must be 'savings' or 'current'.");
    }

    Account* raw = account.get();
    accounts.push_back(std::move(account));
    return raw;
}

Account* Bank::findAccount(const std::string& accountNo) {
    for (const std::unique_ptr<Account>& account : accounts) {
        if (account->accountNo == accountNo) {
            return account.get();
        }
    }
    throw std::invalid_argument("Account '" + accountNo + "' not found.");
}

const Account* Bank::findAccount(const std::string& accountNo) const {
    for (const std::unique_ptr<Account>& account : accounts) {
        if (account->accountNo == accountNo) {
            return account.get();
        }
    }
    throw std::invalid_argument("Account '" + accountNo + "' not found.");
}

void Bank::transfer(const std::string& fromNo, const std::string& toNo, double amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Transfer amount must be positive.");
    }
    if (fromNo == toNo) {
        throw std::invalid_argument("Cannot transfer to the same account.");
    }

    Account* source = findAccount(fromNo);
    Account* destination = findAccount(toNo);

    source->withdraw(amount);
    destination->deposit(amount);

    source->relabelLastTransaction("TRANSFER OUT");
    destination->relabelLastTransaction("TRANSFER IN");
}

std::map<std::string, double> Bank::applyMonthlyInterestToAllSavings() {
    std::map<std::string, double> results;

    for (const std::unique_ptr<Account>& account : accounts) {
        if (auto* savings = dynamic_cast<SavingsAccount*>(account.get())) {
            results[savings->accountNo] = savings->applyMonthlyInterest();
        }
    }

    return results;
}

void Bank::listAll() const {
    std::cout << "\n======================================================================\n";
    std::cout << "  " << name << " - All Accounts (" << accounts.size() << " total)\n";
    std::cout << "======================================================================\n";

    if (accounts.empty()) {
        std::cout << "  No accounts registered.\n";
    } else {
        for (const std::unique_ptr<Account>& account : accounts) {
            std::cout << "  " << account->toString() << "\n";
        }
    }

    std::cout << "======================================================================\n\n";
}

const std::vector<std::unique_ptr<Account>>& Bank::getAccounts() const {
    return accounts;
}
