# Personal Budget Manager

## Overview

Personal Budget Manager is a C++ application designed to help users track their income, expenses, and savings. The project uses object-oriented programming principles to organize financial transactions and calculate their effects on a user's available balance.

## Features

The application is designed to support:

- **Income Tracking:** Record income and add it to the available balance
- **Expense Tracking:** Record expenses and subtract them from the available balance
- **Savings Tracking:** Allocate money toward savings while updating available funds
- **Transaction Management:** Store transaction amounts, dates, and descriptions
- **Balance Calculation:** Calculate how individual transactions affect the balance
- **Input Validation:** Reject transactions with negative amounts

## Class Structure

The project uses four classes:

### Transactions (Base Class)
Stores information shared by all transactions, including:
- Amount in cents
- Transaction date
- Transaction description

Provides methods for validating amounts, updating transaction information, and converting dollars to cents.

### Income (Derived Class)
Represents incoming money and increases the available balance.

### Expense (Derived Class)
Represents spending and decreases the available balance.

### Savings (Derived Class)
Represents money allocated to savings and decreases the available spending balance.

The derived classes will override the base class's `calculate_balance_effect()` function using inheritance and polymorphism.

## Technologies

- C++
- C++ Standard Library
- Object-Oriented Programming
- Git and GitHub

## Project Structure

```text
personal-budget-manager/
├── Transactions.h
├── Transactions.cpp
├── Income.h
├── Income.cpp
├── Expense.h
├── Expense.cpp
├── Savings.h
├── Savings.cpp
├── main.cpp
└── README.md
```

*This is the planned project structure. Some files and features are still under development.*

## Development Status

**In Progress**

The `Transactions` base class has been implemented, including transaction validation, amount conversion, and transaction updates.

The income, expense, and savings classes, along with the main application interface, are planned for subsequent development.

## Future Improvements

- Store multiple transactions using vectors
- Display transaction history
- Calculate total income and expenses
- Track savings progress
- Provide a summary of the user's financial balance

## Contributors

Developed as a collaborative C++ programming project by a three-person team.