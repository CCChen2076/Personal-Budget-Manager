
#ifndef EXPENSE_H
#define EXPENSE_H

#include "Transactions.h"

class Expense : public Transactions {
public:
    Expense();

    long long calculate_balance_effect() const override;
};

#endif
