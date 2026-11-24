#ifndef BUDGET_MANAGER_H
#define BUDGET_MANAGER_H

#include <vector>
#include <string>
#include "Transactions.h"

struct CategoryBudget {
    std::string category;
    long long limit_in_cents;
};

class BudgetManager {
public:
    BudgetManager();
    ~BudgetManager();

    void add_transaction(Transactions* t);
    void set_category_limit(const std::string& category, double limit_in_dollars);

    long long calculate_net_balance_cents() const;
    long long get_total_savings_cents() const;
    long long get_category_spent_cents(const std::string& category) const;

    void print_all_transactions() const;
    void print_budget_status() const;

    bool save_to_file(const std::string& filename) const;
    bool load_from_file(const std::string& filename);

private:
    void clear_ledger();
    std::vector<Transactions*> ledger_;
    std::vector<CategoryBudget> budgets_;
};

#endif
