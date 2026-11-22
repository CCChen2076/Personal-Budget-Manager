#ifndef SAVINGS_H
#define SAVINGS_H

#include "Transactions.h"

class Savings : public Transactions {
public:
    Savings();

    long long calculate_balance_effect(long long current_balance) const override;
};

#endif
