
#include <iostream>
#include <string>
#include "Expense.h"

using namespace std;

// Default constructor
Expense::Expense() : Transactions()
{
}

// Subtract expense from current balance
long long Expense::calculate_balance_effect(long long current_balance) const
{
    return current_balance - get_amount_in_cents();
}

