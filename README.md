# Personal Budget Manager

## Overview

Personal Budget Manager is a C++ command-line application developed to help users manage their income, expenses, savings, and personal budgets. The project applies object-oriented programming and data structures to organize financial transactions, maintain transaction history, and calculate available balances.

Developed as a collaborative undergraduate programming project, the application demonstrates the practical implementation of fundamental C++ concepts in personal financial management.

## Features

- **Income Tracking:** Record income, including recurring income
- **Expense Tracking:** Record and categorize expenses
- **Savings Management:** Allocate funds toward savings
- **Transaction Management:** Add, edit, delete, and display financial transactions
- **Category Budgeting:** Establish spending limits for individual expense categories
- **Financial Summary:** View available balances, savings, and budget information
- **Data Persistence:** Save and retrieve financial records through local file storage
- **Interactive Interface:** Navigate application features through a command-line menu

## Getting Started

### Prerequisites

- C++ compiler supporting C++11 or later (GCC or Clang)
- Git
- Terminal or command prompt

### 1. Clone the Repository

```bash
git clone https://github.com/CCChen2076/Personal-Budget-Manager.git
cd Personal-Budget-Manager
```

### 2. Compile the Program

```bash
g++ -std=c++11 -Wall -Wextra *.cpp -o budget
```

### 3. Run the Application

On macOS or Linux:

```bash
./budget
```

### 4. Application Menu

```text
=== Personal Finance Manager ===

1. Add Income
2. Add Expense
3. Edit Income or Expense
4. Delete Income or Expense
5. Add Savings Contribution
6. Set Category Budget Limit
7. View All Transactions
8. View Budget & Balance Summary
9. Save & Exit
```

Select an option by entering its corresponding number and following the instructions displayed in the terminal.

Financial records are stored locally in `budget_data.txt`. This file is excluded from version control to prevent saved financial data from being committed to the repository.

## Class Structure

The project contains six classes and supporting data structures.

### Transactions (Abstract Base Class)

Serves as the foundation for all transaction types and defines the shared attributes and behaviors of financial transactions.

### Income (Derived Class)

Represents incoming funds, including recurring income, and increases the available balance.

### Expense (Derived Class)

Represents spending, supports expense categorization, and decreases the available balance.

### Savings (Derived Class)

Represents funds allocated toward savings and adjusts the available spending balance accordingly.

Each derived class overrides the `calculate_balance_effect()` function to determine how its transaction type affects the current balance.

### BudgetManager

Serves as the primary management class of the final application. It manages financial transactions, category budgets, savings calculations, financial summaries, and local file storage.

Its development builds upon the transaction management concepts established in the original Ledger implementation.

### Ledger

Represents the original transaction management implementation using a doubly linked list. Its functionality includes transaction insertion, removal, searching, history display, and running balance calculations.

The Ledger served as a reference during the development of BudgetManager and is retained in the repository to demonstrate the project's development process and the implementation of linked lists, pointer manipulation, and dynamic memory management.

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
- Abstract Classes and Virtual Functions
- Doubly Linked Lists
- Vectors
- Pointers and Dynamic Memory Management
- File Input and Output
- Git and GitHub

## Project Structure

```text
Personal-Budget-Manager/
├── BudgetManager.h
├── BudgetManager.cpp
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

## Contributors

Developed by a three-person undergraduate team as a collaborative C++ programming project for CSCI 103 at the University of Southern California.