#ifndef INCOME_H
#define INCOME_H

#include <string>
#include "Transactions.h"

class Income : public Transactions {
public:
    // Default constructor
    Income();
    Income(double amount_in_dollars, const std::string& category, 
           const std::string& date, const std::string& description, 
           const std::string& source);

    // Getters and setters for category and source
    std::string get_category() const;
    std::string get_source() const;
    void set_category(const std::string& category);
    void set_source(const std::string& source);

    // Polymorphic override required by Transactions
    long long calculate_balance_effect(long long current_balance) const override;

    // Print a summary of the income transaction
    void print_summary() const;


private:
    // Additional attributes specific to Income
    std::string category_;
    std::string source_;
};

#endif
