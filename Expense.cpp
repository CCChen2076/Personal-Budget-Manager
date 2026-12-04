#include <iostream>
#include <iomanip>
#include <sstream>
#include "Expense.h"

using namespace std;

// Constructors
Expense::Expense()
    : Transactions(), category_(""), is_recurring_(false)
{
}

// Non-default constructor
Expense::Expense(double amount_in_dollars, const string& category,
                 const string& date, const string& description,
                 bool is_recurring)
    : Transactions(), category_(category), is_recurring_(is_recurring)
{
    update_transaction(amount_in_dollars, date, description);
}

// Getters and setters
string Expense::get_category() const {
    return category_;
}

// Get whether the expense is recurring
bool Expense::get_is_recurring() const {
    return is_recurring_;
}

// Set the category of the expense
void Expense::set_category(const string& category) {
    category_ = category;
}

// Set whether the expense is recurring
void Expense::set_is_recurring(bool is_recurring) {
    is_recurring_ = is_recurring;
}

// Non-trivial helper
long long Expense::calculate_annual_cost_cents() const {
    if (is_recurring_) {
        return get_amount_in_cents() * 12;
    }
    return get_amount_in_cents();
}

// Polymorphic overrides calculate
long long Expense::calculate_balance_effect(long long current_balance) const {
    return current_balance - get_amount_in_cents();
}

// Polymorphic overrides to print a summary of the expense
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

// Polymorphic overrides to get the type of the transaction
string Expense::get_type() const {
    return "EXPENSE";
}

// Polymorphic overrides to serialize the expense for file I/O
string Expense::serialize() const {
    ostringstream oss;
    oss << "EXPENSE|" << get_amount_in_cents() << "|"
        << get_date_of_transaction() << "|"
        << get_description_of_transaction() << "|"
        << category_ << "|" << (is_recurring_ ? "1" : "0");
    return oss.str();
}
