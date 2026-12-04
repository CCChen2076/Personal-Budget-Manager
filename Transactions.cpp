#include <string>
#include <cmath>
#include <cctype>
#include "Transactions.h"

Transactions::Transactions() {
    amount_in_cents = 0;
    date_of_transaction = "";
    description_of_transaction = "";
}

long long Transactions::convert_to_cents(double user_amount_in_dollars) {
    amount_in_cents = static_cast<long long>(round(100.0 * user_amount_in_dollars));
    return amount_in_cents;
}

long long Transactions::get_amount_in_cents() const {
    return amount_in_cents;
}

std::string Transactions::get_date_of_transaction() const {
    return date_of_transaction;
}

std::string Transactions::get_description_of_transaction() const {
    return description_of_transaction;
}

bool Transactions::valid_transaction(double user_amount_in_dollars) const {
    if (user_amount_in_dollars < 0) {
        return false;
    }
    return true;
}

bool Transactions::valid_date(const std::string& date) const {
    if (date.length() != 10 || date[2] != '/' || date[5] != '/') {
        return false;
    }
    for (size_t i = 0; i < date.length(); i++) {
        if (i == 2 || i == 5) {
            continue;
        }
        if (!isdigit(static_cast<unsigned char>(date[i]))) {
            return false;
        }
    }
    return true;
}

void Transactions::update_transaction(double user_amount_in_dollars, std::string user_date_of_transaction, std::string user_description_of_transaction) {
    if (!valid_transaction(user_amount_in_dollars)) {
        return;
    }
    convert_to_cents(user_amount_in_dollars);
    date_of_transaction = user_date_of_transaction;
    description_of_transaction = user_description_of_transaction;
}
