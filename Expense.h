

#ifndef EXPENSE_H
#define EXPENSE_H

#include "Transactions.h"

class Expense : public Transactions {
public:
    // Default constructor
    Expense();

    // Calculate new balance after expense
    long long calculate_balance_effect(long long current_balance) const override;
};

#endif

