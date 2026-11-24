#ifndef INCOME_H
#define INCOME_H

#include <string>
#include "Transactions.h"

class Income : public Transactions {
public:
    // Constructors
    Income();
    Income(double amount_in_dollars, const std::string& category,
           const std::string& date, const std::string& description,
           const std::string& source);

    // Getters and setters
    std::string get_category() const override;
    std::string get_source() const;
    void set_category(const std::string& category);
    void set_source(const std::string& source);

    // Polymorphic overrides
    long long calculate_balance_effect(long long current_balance) const override;
    void print_summary() const override;
    std::string get_type() const override;
    std::string serialize() const override;

private:
    std::string category_;
    std::string source_;
};

#endif
