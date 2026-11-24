#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <cstdlib>
#include "BudgetManager.h"
#include "Income.h"
#include "Expense.h"
#include "Savings.h"

using namespace std;

BudgetManager::BudgetManager() {
}

BudgetManager::~BudgetManager() {
    clear_ledger();
}

void BudgetManager::clear_ledger() {
    for (size_t i = 0; i < ledger_.size(); i++) {
        delete ledger_[i];
    }
    ledger_.clear();
}

void BudgetManager::add_transaction(Transactions* t) {
    if (t != nullptr) {
        ledger_.push_back(t);
    }
}

void BudgetManager::set_category_limit(const string& category, double limit_in_dollars) {
    long long cents = round(100 * limit_in_dollars);
    for (size_t i = 0; i < budgets_.size(); i++) {
        if (budgets_[i].category == category) {
            budgets_[i].limit_in_cents = cents;
            return;
        }
    }
    CategoryBudget b;
    b.category = category;
    b.limit_in_cents = cents;
    budgets_.push_back(b);
}

long long BudgetManager::calculate_net_balance_cents() const {
    long long balance = 0;
    for (size_t i = 0; i < ledger_.size(); i++) {
        // Polymorphic call: adds for Income, subtracts for Expense & Savings
        balance = ledger_[i]->calculate_balance_effect(balance);
    }
    return balance;
}

long long BudgetManager::get_total_savings_cents() const {
    long long total = 0;
    for (size_t i = 0; i < ledger_.size(); i++) {
        if (ledger_[i]->get_type() == "SAVINGS") {
            total += ledger_[i]->get_amount_in_cents();
        }
    }
    return total;
}

long long BudgetManager::get_category_spent_cents(const string& category) const {
    long long spent = 0;
    for (size_t i = 0; i < ledger_.size(); i++) {
        if (ledger_[i]->get_type() == "EXPENSE" &&
            ledger_[i]->get_category() == category) {
            spent += ledger_[i]->get_amount_in_cents();
        }
    }
    return spent;
}

void BudgetManager::print_all_transactions() const {
    if (ledger_.size() == 0) {
        cout << "No transactions recorded yet." << endl;
        return;
    }
    cout << "\n--- Transaction Ledger ---" << endl;
    for (size_t i = 0; i < ledger_.size(); i++) {
        cout << (i + 1) << ". ";
        ledger_[i]->print_summary();
    }
}

void BudgetManager::print_budget_status() const {
    double net_dollars = calculate_net_balance_cents() / 100.0;
    double savings_dollars = get_total_savings_cents() / 100.0;

    cout << "\n--- Budget & Balance Summary ---" << endl;
    cout << "Net Spendable Balance: $" << fixed << setprecision(2) << net_dollars << endl;
    cout << "Total Allocated to Savings: $" << fixed << setprecision(2) << savings_dollars << endl;

    if (budgets_.size() == 0) {
        cout << "No category budgets set." << endl;
        return;
    }

    for (size_t i = 0; i < budgets_.size(); i++) {
        string cat = budgets_[i].category;
        double limit = budgets_[i].limit_in_cents / 100.0;
        double spent = get_category_spent_cents(cat) / 100.0;
        double remaining = limit - spent;

        cout << "Category: " << cat
             << " | Spent: $" << spent << " / $" << limit;
        if (remaining < 0) {
            cout << " [OVER BUDGET by $" << -remaining << "]";
        } else {
            cout << " ($" << remaining << " left)";
        }
        cout << endl;
    }
}

bool BudgetManager::save_to_file(const string& filename) const {
    ofstream ofile(filename.c_str());
    if (ofile.fail()) {
        return false;
    }

    // Save category budgets
    ofile << budgets_.size() << endl;
    for (size_t i = 0; i < budgets_.size(); i++) {
        ofile << budgets_[i].category << "|" << budgets_[i].limit_in_cents << endl;
    }

    // Save transactions polymorphically
    ofile << ledger_.size() << endl;
    for (size_t i = 0; i < ledger_.size(); i++) {
        ofile << ledger_[i]->serialize() << endl;
    }

    ofile.close();
    return true;
}

bool BudgetManager::load_from_file(const string& filename) {
    ifstream ifile(filename.c_str());
    if (ifile.fail()) {
        return false;
    }

    clear_ledger();
    budgets_.clear();

    int num_budgets = 0;
    ifile >> num_budgets;
    string dummy;
    getline(ifile, dummy);

    for (int i = 0; i < num_budgets; i++) {
        string cat, cents_str;
        getline(ifile, cat, '|');
        getline(ifile, cents_str);
        CategoryBudget b;
        b.category = cat;
        b.limit_in_cents = atoll(cents_str.c_str());
        budgets_.push_back(b);
    }

    int num_transactions = 0;
    ifile >> num_transactions;
    getline(ifile, dummy);

    for (int i = 0; i < num_transactions; i++) {
        string type, cents_str, date, desc, field5, field6;
        getline(ifile, type, '|');
        getline(ifile, cents_str, '|');
        getline(ifile, date, '|');
        getline(ifile, desc, '|');
        getline(ifile, field5, '|');
        getline(ifile, field6);

        double dollars = atoll(cents_str.c_str()) / 100.0;
        if (type == "INCOME") {
            add_transaction(new Income(dollars, field5, date, desc, field6));
        } else if (type == "EXPENSE") {
            bool recurring = (field6 == "1");
            add_transaction(new Expense(dollars, field5, date, desc, recurring));
        } else if (type == "SAVINGS") {
            double rate = atof(field6.c_str());
            add_transaction(new Savings(dollars, field5, date, desc, rate));
        }
    }

    ifile.close();
    return true;
}
