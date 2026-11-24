#include <iostream>
#include <iomanip>
#include <sstream>
#include "Expense.h"

using namespace std;

Expense::Expense()
    : Transactions(), category_(""), is_recurring_(false)
{
}

Expense::Expense(double amount_in_dollars, const string& category,
                 const string& date, const string& description,
                 bool is_recurring)
    : Transactions(), category_(category), is_recurring_(is_recurring)
{
    update_transaction(amount_in_dollars, date, description);
}

string Expense::get_category() const {
    return category_;
}

bool Expense::get_is_recurring() const {
    return is_recurring_;
}

void Expense::set_category(const string& category) {
    category_ = category;
}

void Expense::set_is_recurring(bool is_recurring) {
    is_recurring_ = is_recurring;
}

long long Expense::calculate_annual_cost_cents() const {
    if (is_recurring_) {
        return get_amount_in_cents() * 12;
    }
    return get_amount_in_cents();
}

long long Expense::calculate_balance_effect(long long current_balance) const {
    return current_balance - get_amount_in_cents();
}

void Expense::print_summary() const {
    double dollars = get_amount_in_cents() / 100.0;
    cout << "[" << get_date_of_transaction() << "] EXPENSE"
         << " | -$" << fixed << setprecision(2) << dollars
         << " | Category: " << category_;
    if (is_recurring_) {
        cout << " [Recurring]";
    }
    cout << " (" << get_description_of_transaction() << ")" << endl;
}

string Expense::get_type() const {
    return "EXPENSE";
}

string Expense::serialize() const {
    ostringstream oss;
    oss << "EXPENSE|" << get_amount_in_cents() << "|"
        << get_date_of_transaction() << "|"
        << get_description_of_transaction() << "|"
        << category_ << "|" << (is_recurring_ ? "1" : "0");
    return oss.str();
}
