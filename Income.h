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
           const std::string& source, bool is_recurring);

    // Getters and setters
    std::string get_category() const override;
    std::string get_source() const;
    bool get_is_recurring() const;
    void set_category(const std::string& category);
    void set_source(const std::string& source);
    void set_is_recurring(bool is_recurring);

    // Polymorphic overrides
    long long calculate_balance_effect(long long current_balance) const override;
    void print_summary() const override;
    std::string get_type() const override;
    std::string serialize() const override;

private:
    std::string category_;
    std::string source_;
    bool is_recurring_;
};

#endif
