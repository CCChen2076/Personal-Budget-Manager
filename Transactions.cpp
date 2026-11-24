#include <string>
#include <cmath>
#include "Transactions.h"

using namespace std;

Transactions::Transactions() {
    amount_in_cents = 0;
    date_of_transaction = "";
    description_of_transaction = "";
}

long long Transactions::convert_to_cents(double user_amount_in_dollars) {
    amount_in_cents = round(100 * user_amount_in_dollars);
    return amount_in_cents;
}

long long Transactions::get_amount_in_cents() const {
    return amount_in_cents;
}

string Transactions::get_date_of_transaction() const {
    return date_of_transaction;
}

string Transactions::get_description_of_transaction() const {
    return description_of_transaction;
}

bool Transactions::valid_transaction(double user_amount_in_dollars) const {
    if (user_amount_in_dollars < 0) {
        return false;
    }
    return true;
}

void Transactions::update_transaction(double user_amount_in_dollars,
                                      string user_date_of_transaction,
                                      string user_description_of_transaction) {
    if (!valid_transaction(user_amount_in_dollars)) {
        return;
    }
    convert_to_cents(user_amount_in_dollars);
    date_of_transaction = user_date_of_transaction;
    description_of_transaction = user_description_of_transaction;
}
