#include <iostream>
#include <string>
#include "Savings.h"

using namespace std;

// Constructor
Savings::Savings() : Transactions()
{
}

// Calculate how savings affects available balance
long long Savings::calculate_balance_effect(long long current_balance) const
{
    return current_balance - get_amount_in_cents();
}
