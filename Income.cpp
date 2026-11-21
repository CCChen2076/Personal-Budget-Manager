#include <iostream>
#include <iomanip>
#include "income.h"

using namespace std;

Income::Income(double amount, const string& category,
               const string& date, const string& desc,
               const string& source)
    : Transaction(amount, category, date, desc), source_(source)
{
}

string Income::getSource() const {
    return source_;
}

double Income::getSignedAmount() const {
    return amount_;
}

string Income::getType() const {
    return "INCOME";
}

void Income::printSummary() const {
    cout << "[" << date_ << "] " << getType()
         << " | +$" << fixed << setprecision(2) << amount_
         << " | Category: " << category_
         << " | Source: " << source_
         << " (" << description_ << ")" << endl;
}

string Income::getExtraData() const {
    return source_;
}
