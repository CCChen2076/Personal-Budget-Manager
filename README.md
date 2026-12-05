# Personal Budget Manager

## Overview

Personal Budget Manager is a C++ application developed to help users manage their income, expenses, and savings. The project combines object-oriented programming and data structures to organize financial transactions, maintain transaction history, and calculate a user's available balance.

Through this project, our team aims to apply fundamental C++ programming concepts to a practical financial management application.

## Features

- **Income Tracking:** Record income and increase the available balance
- **Expense Tracking:** Record expenses and decrease the available balance
- **Savings Tracking:** Allocate money toward savings and update available funds
- **Transaction Management:** Store transaction amounts, dates, and descriptions
- **Balance Tracking:** Maintain a running balance after each transaction
- **Transaction History:** Display all recorded transactions in insertion order
- **Transaction Search:** Find and display transactions associated with a specified date
- **Transaction Removal:** Remove the most recently recorded transaction
- **Amount Validation:** Prevent negative transaction amounts from being recorded

## Class Structure

The application consists of five classes and a supporting structure.

### Transactions (Abstract Base Class)

Serves as the foundation for all transaction types. It stores transaction amounts in cents, dates, and descriptions while providing methods for amount validation, conversion, and transaction updates.

### Income (Derived Class)

Represents incoming funds and increases the available balance.

### Expense (Derived Class)

Represents spending and decreases the available balance.

### Savings (Derived Class)

Represents funds allocated toward savings and decreases the available spending balance.

Each derived class overrides the `calculate_balance_effect()` function to determine how its transaction type affects the current balance.

### Ledger

Manages transactions through a doubly linked list. The class is responsible for adding and removing transactions, searching transaction records, displaying transaction history, and maintaining the running balance.

The Ledger also manages the allocation and deallocation of its dynamically allocated entries and transaction objects.

### LedgerEntry (Struct)

Represents an individual node within the doubly linked list. Each entry stores:

- A pointer to a transaction object
- The balance after the transaction
- A pointer to the next entry
- A pointer to the previous entry

## Technologies and Programming Concepts

- C++11
- C++ Standard Library
- Object-Oriented Programming
- Encapsulation and Abstraction
- Inheritance and Polymorphism
- Doubly Linked Lists
- Pointers and Dynamic Memory Management
- Git and GitHub

## Project Structure

```text
Personal-Budget-Manager/
├── Transactions.h
├── Transactions.cpp
├── Income.h
├── Income.cpp
├── Expense.h
├── Expense.cpp
├── Savings.h
├── Savings.cpp
├── Ledger.h
├── Ledger.cpp
├── main.cpp
├── .gitignore
└── README.md
```

## Compilation and Execution

Compile the project using a C++11-compatible compiler:

```bash
g++ -std=c++11 -Wall -Wextra Transactions.cpp Income.cpp Expense.cpp Savings.cpp Ledger.cpp main.cpp -o budget
```

Run the application:

```bash
./budget
```

## Development Status

**In Progress**

The core transaction classes and Ledger data structure have been implemented. All source files have been successfully compiled and linked.

Current development focuses on integrating these components into an interactive command-line interface, testing transaction functionality, and verifying memory management.

## Future Improvements

- Calculate total income, expenses, and savings
- Provide a comprehensive financial summary
- Track savings goals and progress
- Improve input validation and error handling
- Save and retrieve transaction history through file storage

## Contributors

Developed by a three-person undergraduate team as a collaborative C++ programming project for CSCI 103 at the University of Southern California.
