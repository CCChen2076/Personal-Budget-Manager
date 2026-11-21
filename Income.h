#ifndef INCOME_H
#define INCOME_H

#include "transaction.h"

class Income : public Transaction {
public:
    Income(double amount, const std::string& category, 
           const std::string& date, const std::string& desc, 
           const std::string& source);

    std::string getSource() const;

    double getSignedAmount() const override;
    std::string getType() const override;
    void printSummary() const override;
    std::string getExtraData() const override;

private:
    std::string source_;
};

#endif
