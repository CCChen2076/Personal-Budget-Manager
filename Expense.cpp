
#include <iostream>
#include <string>
#include "Expense.h"

using namespace std;

// Constructor
Expense::Expense() : Transactions()
{
}

// Calculate how expense affects balance
long long Expense::calculate_balance_effect() const
{
    return -get_amount_in_cents();
}
