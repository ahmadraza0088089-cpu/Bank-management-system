#include "Bank.h"
#include "CurrentAccount.h"
#include "SavingsAccount.h"
#include "Transaction.h"

#include <iostream>
#include <iomanip>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

double promptFloat(const std::string& message) {
    while (true) {
        std::cout << message;
        std::string raw;
        std::getline(std::cin, raw);

        try {
            size_t idx = 0;
            const double value = std::stod(raw, &idx);
            if (idx != raw.size()) {
                throw std::invalid_argument("trailing characters");
            }
            return value;
        } catch (...) {
            std::cout << "  Invalid number. Please try again.\n";
        }
    }
}

void printMenu() {
    std::cout << "\n--------------------------------------------------\n";
    std::cout << "  BANK ACCOUNT SYSTEM\n";
    std::cout << "--------------------------------------------------\n";
    std::cout << "  1. Create Savings Account\n";
    std::cout << "  2. Create Current Account\n";
    std::cout << "  3. List All Accounts\n";
    std::cout << "  4. Find Account by Number\n";
    std::cout << "  5. Deposit\n";
    std::cout << "  6. Withdraw\n";
    std::cout << "  7. Transfer\n";
    std::cout << "  8. View Statement\n";
    std::cout << "  9. Apply Monthly Interest (Savings)\n";
    std::cout << "  0. Exit\n";
    std::cout << "--------------------------------------------------\n";
}

Bank createDemoObjects() {
    Bank bank("City Trust Bank");

    Transaction sampleTxDeposit("DEPOSIT", 1000.0, 1000.0);
    Transaction sampleTxWithdraw("WITHDRAW", -250.0, 750.0);
    std::cout << "Sample Transaction objects:\n";
    std::cout << "  " << sampleTxDeposit.toString() << "\n";
    std::cout << "  " << sampleTxWithdraw.toString() << "\n\n";

    SavingsAccount* aliceSavings =
        dynamic_cast<SavingsAccount*>(bank.createAccount("savings", "Alice Khan", 5000.0));
    SavingsAccount* bobSavings = dynamic_cast<SavingsAccount*>(
        bank.createAccount("savings", "Bob Ahmed", 1200.0, 0.04, 500.0));

    CurrentAccount* charlieCurrent =
        dynamic_cast<CurrentAccount*>(bank.createAccount("current", "Charlie Ali", 800.0));
    CurrentAccount* dianaCurrent = dynamic_cast<CurrentAccount*>(
        bank.createAccount("current", "Diana Noor", 0.0, -1.0, -1.0, 1500.0));

    aliceSavings->deposit(500.0);
    charlieCurrent->withdraw(300.0);
    dianaCurrent->withdraw(400.0);

    bank.transfer(aliceSavings->accountNo, charlieCurrent->accountNo, 1000.0);

    const std::map<std::string, double> interestResults = bank.applyMonthlyInterestToAllSavings();
    std::cout << "Monthly interest applied:\n";
    for (const auto& entry : interestResults) {
        std::cout << "  " << entry.first << ": +" << std::fixed << std::setprecision(2)
                  << entry.second << "\n";
    }
    std::cout << "\n";

    (void)bobSavings;
    return bank;
}

void runMenu(Bank& bank) {
    while (true) {
        printMenu();
        std::cout << "Enter choice: ";
        std::string choice;
        std::getline(std::cin, choice);

        try {
            if (choice == "0") {
                std::cout << "\nThank you for banking with us. Goodbye!\n\n";
                break;
            }
            if (choice == "1") {
                std::cout << "Owner name: ";
                std::string name;
                std::getline(std::cin, name);
                const double balance = promptFloat("Opening balance: ");
                Account* acc = bank.createAccount("savings", name, balance);
                std::cout << "\n  Savings account created: " << acc->toString() << "\n\n";
            } else if (choice == "2") {
                std::cout << "Owner name: ";
                std::string name;
                std::getline(std::cin, name);
                const double balance = promptFloat("Opening balance: ");
                const double limit = promptFloat("Overdraft limit: ");
                Account* acc = bank.createAccount("current", name, balance, -1.0, -1.0, limit);
                std::cout << "\n  Current account created: " << acc->toString() << "\n\n";
            } else if (choice == "3") {
                bank.listAll();
            } else if (choice == "4") {
                std::cout << "Account number: ";
                std::string accNo;
                std::getline(std::cin, accNo);
                Account* acc = bank.findAccount(accNo);
                std::cout << "\n  Found: " << acc->toString() << "\n\n";
            } else if (choice == "5") {
                std::cout << "Account number: ";
                std::string accNo;
                std::getline(std::cin, accNo);
                const double amount = promptFloat("Deposit amount: ");
                Account* acc = bank.findAccount(accNo);
                acc->deposit(amount);
                std::cout << "\n  Deposited " << std::fixed << std::setprecision(2) << amount
                          << ". New balance: " << acc->getBalance() << "\n\n";
            } else if (choice == "6") {
                std::cout << "Account number: ";
                std::string accNo;
                std::getline(std::cin, accNo);
                const double amount = promptFloat("Withdraw amount: ");
                Account* acc = bank.findAccount(accNo);
                acc->withdraw(amount);
                std::cout << "\n  Withdrew " << std::fixed << std::setprecision(2) << amount
                          << ". New balance: " << acc->getBalance() << "\n\n";
                if (auto* current = dynamic_cast<CurrentAccount*>(acc)) {
                    std::cout << "  Overdraft used: " << current->getOverdraftUsed() << " / "
                              << current->overdraftLimit << "\n\n";
                }
            } else if (choice == "7") {
                std::cout << "From account: ";
                std::string fromNo;
                std::getline(std::cin, fromNo);
                std::cout << "To account: ";
                std::string toNo;
                std::getline(std::cin, toNo);
                const double amount = promptFloat("Transfer amount: ");
                bank.transfer(fromNo, toNo, amount);
                std::cout << "\n  Transferred " << std::fixed << std::setprecision(2) << amount
                          << " from " << fromNo << " to " << toNo << ".\n\n";
            } else if (choice == "8") {
                std::cout << "Account number: ";
                std::string accNo;
                std::getline(std::cin, accNo);
                Account* acc = bank.findAccount(accNo);
                acc->printStatement();
            } else if (choice == "9") {
                const std::map<std::string, double> results = bank.applyMonthlyInterestToAllSavings();
                if (results.empty()) {
                    std::cout << "\n  No savings accounts found.\n\n";
                } else {
                    std::cout << "\n  Monthly interest applied to savings accounts:\n";
                    for (const auto& entry : results) {
                        std::cout << "    " << entry.first << ": +" << std::fixed
                                  << std::setprecision(2) << entry.second << "\n";
                    }
                    std::cout << "\n";
                }
            } else {
                std::cout << "\n  Invalid choice. Please select 0-9.\n\n";
            }
        } catch (const std::exception& exc) {
            std::cout << "\n  Error: " << exc.what() << "\n\n";
        }
    }
}

}  // namespace

int main() {
    std::cout << "\n==================================================\n";
    std::cout << "  Loading demo bank with sample account objects...\n";
    std::cout << "==================================================\n";

    Bank bank = createDemoObjects();

    std::cout << "Pre-loaded accounts:\n";
    bank.listAll();

    std::cout << "Sample statement - Alice's Savings:\n";
    if (!bank.getAccounts().empty()) {
        bank.getAccounts().front()->printStatement();
    }

    runMenu(bank);
    return 0;
}
