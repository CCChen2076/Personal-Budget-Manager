#ifndef SAVINGS_H
#define SAVINGS_H

#include <string>
#include "Transactions.h"

class Savings : public Transactions {
public:
    // Constructors
    Savings();
    Savings(double amount_in_dollars, const std::string& goal_name,
            const std::string& date, const std::string& description,
            double interest_rate);

    // Getters and setters
    std::string get_goal_name() const;
    double get_interest_rate() const;
    void set_goal_name(const std::string& goal_name);
    void set_interest_rate(double interest_rate);

    // Non-trivial helper: projected 1-year interest earned in cents
    long long calculate_projected_interest_cents() const;

    // Polymorphic overrides
    long long calculate_balance_effect(long long current_balance) const override;
    void print_summary() const override;
    std::string get_type() const override;
    std::string serialize() const override;

private:
    std::string goal_name_;
    double interest_rate_;
};

#endif
