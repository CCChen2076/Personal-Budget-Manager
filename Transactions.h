#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H

#include <string>

class Transactions {
public:
    // Default constructor
    Transactions();

    // Virtual destructor
    virtual ~Transactions() = default;

    // Getters
    long long get_amount_in_cents() const;
    std::string get_date_of_transaction() const;
    std::string get_description_of_transaction() const;

    // Validation and update
    bool valid_transaction(double user_amount_in_dollars) const;
    void update_transaction(double user_amount_in_dollars,
                            std::string user_date_of_transaction,
                            std::string user_description_of_transaction);

    // Polymorphic interface used by BudgetManager
    virtual long long calculate_balance_effect(long long current_balance) const = 0;
    virtual void print_summary() const = 0;
    virtual std::string get_type() const = 0;
    virtual std::string serialize() const = 0;

    // Default empty category (overridden by Income and Expense)
    virtual std::string get_category() const { return ""; }

private:
    long long amount_in_cents;
    std::string date_of_transaction;
    std::string description_of_transaction;
    long long convert_to_cents(double user_amount_in_dollars);
};

#endif
