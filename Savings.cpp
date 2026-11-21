#include <iostream>
#include <string>
#include "Savings.h"

using namespace std;

// Constructor
Savings::Savings() : Transactions()
{
}

// Calculate how savings affects available balance
long long Savings::calculate_balance_effect() const
{
    return -get_amount_in_cents();
}
