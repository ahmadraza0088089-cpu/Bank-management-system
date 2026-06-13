cmake_minimum_required(VERSION 3.14)
project(BankManagementSystem CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(bank_system
    main.cpp
    Transaction.cpp
    Account.cpp
    SavingsAccount.cpp
    CurrentAccount.cpp
    Bank.cpp
)
