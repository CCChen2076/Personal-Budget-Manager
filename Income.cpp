#include <iostream>
#include <iomanip>
#include <sstream>
#include "Income.h"

using namespace std;

Income::Income()
    : Transactions(), category_(""), source_(""), is_recurring_(false)
{
}

Income::Income(double amount_in_dollars, const string& category,
               const string& date, const string& description,
               const string& source, bool is_recurring)
    : Transactions(), category_(category), source_(source), is_recurring_(is_recurring)
{
    update_transaction(amount_in_dollars, date, description);
}

string Income::get_category() const {
    return category_;
}

string Income::get_source() const {
    return source_;
}

bool Income::get_is_recurring() const {
    return is_recurring_;
}

void Income::set_category(const string& category) {
    category_ = category;
}

void Income::set_source(const string& source) {
    source_ = source;
}

void Income::set_is_recurring(bool is_recurring) {
    is_recurring_ = is_recurring;
}

long long Income::calculate_balance_effect(long long current_balance) const {
    return current_balance + get_amount_in_cents();
}

void Income::print_summary() const {
    double dollars = get_amount_in_cents() / 100.0;
    cout << "[" << get_date_of_transaction() << "] INCOME"
         << " | +$" << fixed << setprecision(2) << dollars
         << " | Category: " << category_
         << " | Source: " << source_;
    if (is_recurring_) {
        cout << " [Recurring]";
    }
    cout << " (" << get_description_of_transaction() << ")" << endl;
}

string Income::get_type() const {
    return "INCOME";
}

string Income::serialize() const {
    ostringstream oss;
    oss << "INCOME|" << get_amount_in_cents() << "|"
        << get_date_of_transaction() << "|"
        << get_description_of_transaction() << "|"
        << category_ << "|" << source_ << "|"
        << (is_recurring_ ? "1" : "0");
    return oss.str();
}
