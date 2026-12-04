#ifndef EXPENSE_H
#define EXPENSE_H

#include <string>
#include "Transactions.h"

class Expense : public Transactions {
public:
    // Constructors
    Expense();
    Expense(double amount_in_dollars, const std::string& category,
            const std::string& date, const std::string& description,
            bool is_recurring);

    // Getters and setters
    std::string get_category() const override;
    bool get_is_recurring() const;
    void set_category(const std::string& category);
    void set_is_recurring(bool is_recurring);

    // Non-trivial helper: annual cost in cents (12x if recurring, 1x otherwise)
    long long calculate_annual_cost_cents() const;

    // Polymorphic overrides
    long long calculate_balance_effect(long long current_balance) const override;
    void print_summary() const override;
    std::string get_type() const override;
    std::string serialize() const override;

private:
    std::string category_;
    bool is_recurring_;
};

#endif
