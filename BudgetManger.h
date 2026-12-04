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
    bool edit_income_or_expense(size_t index, double new_amount,
                                const std::string& new_category,
                                const std::string& new_date,
                                const std::string& new_desc,
                                const std::string& new_source,
                                bool new_is_recurring);
    bool delete_transaction(size_t index);

    size_t get_ledger_size() const;
    Transactions* get_transaction(size_t index) const;

    void set_category_limit(const std::string& category, double limit_in_dollars);

    long long get_total_income_cents() const;
    long long get_total_expenses_cents() const;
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
