#include <iostream>
#include <iomanip>
#include <cmath>
#include <sstream>
#include "Savings.h"

using namespace std;

Savings::Savings()
    : Transactions(), goal_name_(""), interest_rate_(0.0)
{
}

Savings::Savings(double amount_in_dollars, const string& goal_name,
                 const string& date, const string& description,
                 double interest_rate)
    : Transactions(), goal_name_(goal_name), interest_rate_(interest_rate)
{
    update_transaction(amount_in_dollars, date, description);
}

string Savings::get_goal_name() const {
    return goal_name_;
}

double Savings::get_interest_rate() const {
    return interest_rate_;
}

void Savings::set_goal_name(const string& goal_name) {
    goal_name_ = goal_name;
}

void Savings::set_interest_rate(double interest_rate) {
    interest_rate_ = interest_rate;
}

long long Savings::calculate_projected_interest_cents() const {
    return static_cast<long long>(round(get_amount_in_cents() * interest_rate_));
}

long long Savings::calculate_balance_effect(long long current_balance) const {
    return current_balance - get_amount_in_cents();
}

void Savings::print_summary() const {
    double dollars = get_amount_in_cents() / 100.0;
    double annual_interest = calculate_projected_interest_cents() / 100.0;
    cout << "[" << get_date_of_transaction() << "] SAVINGS"
         << " | $" << fixed << setprecision(2) << dollars
         << " -> Goal: " << goal_name_
         << " (" << (interest_rate_ * 100.0) << "% APY, +$"
         << annual_interest << "/yr)"
         << " [" << get_description_of_transaction() << "]" << endl;
}

string Savings::get_type() const {
    return "SAVINGS";
}

string Savings::serialize() const {
    ostringstream oss;
    oss << "SAVINGS|" << get_amount_in_cents() << "|"
        << get_date_of_transaction() << "|"
        << get_description_of_transaction() << "|"
        << goal_name_ << "|" << interest_rate_;
    return oss.str();
}
