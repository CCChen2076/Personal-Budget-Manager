#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H

#include <string>

class Transactions {
public:

    // Default constructor
    Transactions();

    // Gets the amount in cents
    long long get_amount_in_cents() const;

    // Gets date of transaction
    std::string get_date_of_transaction() const;

    // Gets description of transaction
    std::string get_description_of_transaction() const;

    // Check if the transaction is valid (non-negative amount)
    bool valid_transaction(double user_amount_in_dollars) const;

    // Check if the date matches MM/DD/YYYY format
    bool valid_date(const std::string& date) const;

    // Calculate the effect of the transaction on the current balance
    virtual long long calculate_balance_effect(long long current_balance) const = 0;

    // Polymorphic helpers for BudgetManager display, filtering, and file I/O
    virtual void print_summary() const = 0;
    virtual std::string get_type() const = 0;
    virtual std::string serialize() const = 0;
    virtual std::string get_category() const { return ""; }

    // Update the transaction with new values
    void update_transaction(double user_amount_in_dollars, std::string user_date_of_transaction, std::string user_description_of_transaction);

    // Virtual destructor
    virtual ~Transactions() = default;

private:
    long long amount_in_cents;
    std::string date_of_transaction;
    std::string description_of_transaction;
    long long convert_to_cents(double user_amount_in_dollars);
};

#endif
