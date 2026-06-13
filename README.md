# 🏦 Bank Account Management System

A console-based **Bank Account Management System** developed in **C++** using Object-Oriented Programming (OOP) principles. The project simulates core banking operations such as account creation, deposits, withdrawals, fund transfers, transaction history tracking, and interest calculation.

---

## 📌 Project Overview

This application demonstrates how banking systems manage customer accounts while enforcing business rules such as minimum balance requirements and overdraft limits.

The project is designed to strengthen understanding of OOP concepts including **Encapsulation, Inheritance, Polymorphism, and Constructors**.

---

## 🚀 Features

### 👤 Account Management

* Create Savings Accounts
* Create Current Accounts
* Auto-generate unique account numbers
* Search accounts by account number

### 💰 Banking Operations

* Deposit money
* Withdraw money
* Check account balance
* Transfer funds between accounts

### 📊 Transaction History

* Record all transactions
* Display mini statements
* View transaction details with date and balance updates

### 🏦 Savings Account Features

* Minimum balance enforcement
* Monthly interest calculation
* Automatic interest application

### 🏦 Current Account Features

* Overdraft facility
* Overdraft usage tracking
* Overdraft limit validation

---

## 🎯 OOP Concepts Implemented

### Encapsulation

Sensitive financial information such as account balance is stored in private data members.

```cpp
private:
    double balance;
```

Access to balance is controlled through public member functions:

```cpp
getBalance();
deposit();
withdraw();
```

### Inheritance

Common account functionality is implemented in a base class:

```cpp
class Account
```

Derived classes:

```cpp
class SavingsAccount : public Account
class CurrentAccount : public Account
```

This reduces code duplication and improves maintainability.

### Polymorphism

The `withdraw()` method behaves differently depending on the account type.

#### Savings Account

* Cannot go below minimum balance.

#### Current Account

* Can use overdraft within the allowed limit.

### Constructors

Each account type initializes its own specific settings.

Example:

```cpp
SavingsAccount(string owner, double balance);
CurrentAccount(string owner, double balance);
```

---

## 📂 Project Structure

```text
BankAccountSystem/
│
├── Account.h
├── Account.cpp
│
├── SavingsAccount.h
├── SavingsAccount.cpp
│
├── CurrentAccount.h
├── CurrentAccount.cpp
│
├── Transaction.h
├── Transaction.cpp
│
├── Bank.h
├── Bank.cpp
│
├── main.cpp
│
└── README.md
```

---

## 🧩 Class Design

### Account

#### Attributes

* accountNo
* ownerName
* balance
* dateOpened
* transactionHistory

#### Methods

* deposit()
* getBalance()
* printStatement()
* recordTransaction()

---

### SavingsAccount

#### Additional Attributes

* interestRate
* minimumBalance

#### Methods

* withdraw()
* applyMonthlyInterest()

---

### CurrentAccount

#### Additional Attributes

* overdraftLimit

#### Methods

* withdraw()
* getOverdraftUsed()

---

### Transaction

#### Attributes

* transactionType
* amount
* date
* balanceAfter

#### Methods

* toString()

---

### Bank

#### Attributes

* accounts

#### Methods

* createAccount()
* findAccount()
* transferFunds()
* listAllAccounts()

---

## 🛠️ Installation

### Clone Repository

```bash
git clone https://github.com/your-username/BankAccountSystem.git
```

### Open Project Folder

```bash
cd BankAccountSystem
```

### Compile Project

```bash
g++ *.cpp -o bank
```

### Run Program

```bash
./bank
```

---

## 📋 Sample Menu

```text
===== BANK ACCOUNT MANAGEMENT SYSTEM =====

1. Create Savings Account
2. Create Current Account
3. Deposit Money
4. Withdraw Money
5. Transfer Funds
6. Check Balance
7. View Statement
8. Apply Monthly Interest
9. List All Accounts
0. Exit

Enter Choice:
```

---

## 📚 Learning Outcomes

Through this project, I gained practical experience in:

* Object-Oriented Programming (OOP)
* Encapsulation
* Inheritance
* Polymorphism
* Constructor Design
* Exception Handling
* Financial Transaction Processing
* C++ Class Design

---

## 🔮 Future Improvements

* File Handling for persistent data storage
* User Authentication System
* ATM Simulation
* Loan Management Module
* GUI using Qt
* Database Integration (MySQL)
* Online Banking Features

---

## 👨‍💻 Author

**Ahmad Khan**

* Data Science Student
* Blockchain Developer
* Basketball Player
* OOP Enthusiast

---

## ⭐ Support

If you found this project useful, please consider giving it a ⭐ on GitHub.
