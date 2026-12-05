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

// Constructors and destructors
BudgetManager::BudgetManager() {
}

BudgetManager::~BudgetManager() {
    clear_ledger();
}

// Private helper function to clear the ledger
void BudgetManager::clear_ledger() {
    for (size_t i = 0; i < ledger_.size(); i++) {
        delete ledger_[i];
    }
    ledger_.clear();
}

// Public member functions
void BudgetManager::add_transaction(Transactions* t) {
    if (t != nullptr) {
        ledger_.push_back(t);
    }
}

// Get the number of transactions in the ledger
size_t BudgetManager::get_ledger_size() const {
    return ledger_.size();
}

// Get a transaction by index, returns nullptr if index is out of bounds
Transactions* BudgetManager::get_transaction(size_t index) const {
    if (index >= ledger_.size()) {
        return nullptr;
    }
    return ledger_[index];
}

// Edit an income or expense transaction by index
bool BudgetManager::edit_income_or_expense(size_t index, double new_amount,
                                           const string& new_category,
                                           const string& new_date,
                                           const string& new_desc,
                                           const string& new_source,
                                           bool new_is_recurring) {
    // Check if index is valid and transaction is either income or expense
    if (index >= ledger_.size()) {
        return false;
    }
    
    string type = ledger_[index]->get_type();
    if (type != "INCOME" && type != "EXPENSE") {
        return false;
    }

    // Check if the new amount is valid
    if (!ledger_[index]->valid_transaction(new_amount)) {
        return false;
    }

    // Check if the new date is valid
    if (!ledger_[index]->valid_date(new_date)) {
        return false;
    }

    // Delete the old transaction and create a new one with updated values
    delete ledger_[index];
    if (type == "INCOME") {
        ledger_[index] = new Income(new_amount, new_category, new_date,
                                    new_desc, new_source, new_is_recurring);
    } 
    else {
        ledger_[index] = new Expense(new_amount, new_category, new_date,
                                     new_desc, new_is_recurring);
    }
    return true;
}

// Delete a transaction by index
bool BudgetManager::delete_transaction(size_t index) {
    if (index >= ledger_.size()) {
        return false;
    }
    delete ledger_[index];
    ledger_.erase(ledger_.begin() + index);
    return true;
}

// Set a budget limit for a specific category
void BudgetManager::set_category_limit(const string& category, double limit_in_dollars) {  
    long long cents = static_cast<long long>(round(100.0 * limit_in_dollars));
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

long long BudgetManager::get_total_income_cents() const {
    long long total = 0;
    for (size_t i = 0; i < ledger_.size(); i++) {
        if (ledger_[i]->get_type() == "INCOME") {
            total += ledger_[i]->get_amount_in_cents();
        }
    }
    return total;
}

long long BudgetManager::get_total_expenses_cents() const {
    long long total = 0;
    for (size_t i = 0; i < ledger_.size(); i++) {
        if (ledger_[i]->get_type() == "EXPENSE") {
            total += ledger_[i]->get_amount_in_cents();
        }
    }
    return total;
}

long long BudgetManager::calculate_net_balance_cents() const {
    return get_total_income_cents() - get_total_expenses_cents();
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
    double income_dollars = get_total_income_cents() / 100.0;
    double expense_dollars = get_total_expenses_cents() / 100.0;
    double net_dollars = calculate_net_balance_cents() / 100.0;
    double savings_dollars = get_total_savings_cents() / 100.0;

    cout << "\n--- Budget & Balance Summary ---" << endl;
    cout << fixed << setprecision(2);
    cout << "Total Income:   +$" << income_dollars << endl;
    cout << "Total Expenses: -$" << expense_dollars << endl;
    cout << "Net Balance (Income - Expenses): $" << net_dollars << endl;

    if (savings_dollars > 0.0) {
        cout << "Total Allocated to Savings: $" << savings_dollars << endl;
        cout << "Remaining Cash After Savings: $" << (net_dollars - savings_dollars) << endl;
    }

    if (budgets_.size() == 0) {
        cout << "No category budgets set." << endl;
        return;
    }

    cout << "\n--- Category Budgets ---" << endl;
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

    ofile << budgets_.size() << endl;
    for (size_t i = 0; i < budgets_.size(); i++) {
        ofile << budgets_[i].category << "|" << budgets_[i].limit_in_cents << endl;
    }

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
        string type, cents_str, date, desc, field5;
        getline(ifile, type, '|');
        getline(ifile, cents_str, '|');
        getline(ifile, date, '|');
        getline(ifile, desc, '|');
        getline(ifile, field5, '|');

        double dollars = atoll(cents_str.c_str()) / 100.0;
        if (type == "INCOME") {
            string source, rec_str;
            getline(ifile, source, '|');
            getline(ifile, rec_str);
            bool recurring = (rec_str == "1");
            add_transaction(new Income(dollars, field5, date, desc, source, recurring));
        } else if (type == "EXPENSE") {
            string rec_str;
            getline(ifile, rec_str);
            bool recurring = (rec_str == "1");
            add_transaction(new Expense(dollars, field5, date, desc, recurring));
        } else if (type == "SAVINGS") {
            string rate_str;
            getline(ifile, rate_str);
            double rate = atof(rate_str.c_str());
            add_transaction(new Savings(dollars, field5, date, desc, rate));
        }
    }

    ifile.close();
    return true;
  }
    long long BudgetManager::get_goal_saved_cents(
    const string& goal_name) const {

    long long total = 0;

    for (size_t i = 0; i < ledger_.size(); i++) {
        Savings* saving = dynamic_cast<Savings*>(ledger_[i]);

        if (saving != nullptr &&
            saving->get_goal_name() == goal_name) {

            total += saving->get_amount_in_cents();
        }
    }

    return total;
}

void BudgetManager::print_savings_progress(
    const string& goal_name, double target) const {

    if (target <= 0 || !isfinite(target)) {
        cout << "Invalid savings target." << endl;
        return;
    }

    double saved = get_goal_saved_cents(goal_name) / 100.0;
    double remaining = target - saved;
    double progress = (saved / target) * 100.0;

    cout << fixed << setprecision(2);
    cout << "\n--- Savings Goal Progress ---" << endl;
    cout << "Goal: " << goal_name << endl;
    cout << "Target: $" << target << endl;
    cout << "Saved: $" << saved << endl;
    cout << "Progress: " << progress << "%" << endl;

    if (remaining <= 0) {
        cout << "Congratulations! Goal reached!" << endl;
    } else {
        cout << "Remaining: $" << remaining << endl;
    }

    // Display a visual progress bar
    int bars = progress >= 100 ? 20 :
               static_cast<int>(progress / 5);

    cout << "[";

    for (int i = 0; i < 20; i++) {
        if (i < bars) {
            cout << "#";
        } else {
            cout << "-";
        }
    }

    cout << "]" << endl;
 }
    void BudgetManager::print_monthly_report(
    const string& month, const string& year) const {

    long long income = 0;
    long long expenses = 0;
    long long savings = 0;

    for (size_t i = 0; i < ledger_.size(); i++) {

        string date = ledger_[i]->get_date_of_transaction();

        if (date.length() != 10) {
            continue;
        }

        if (date.substr(0, 2) == month &&
            date.substr(6, 4) == year) {

            string type = ledger_[i]->get_type();
            long long amount = ledger_[i]->get_amount_in_cents();

            if (type == "INCOME") {
                income += amount;
            } else if (type == "EXPENSE") {
                expenses += amount;
            } else if (type == "SAVINGS") {
                savings += amount;
            }
        }
    }

    cout << fixed << setprecision(2);

    cout << "\n--- Monthly Financial Report ---" << endl;
    cout << "Month: " << month << "/" << year << endl;

    cout << "Total Income: $" << income / 100.0 << endl;
    cout << "Total Expenses: $" << expenses / 100.0 << endl;
    cout << "Total Savings: $" << savings / 100.0 << endl;

    cout << "Remaining Balance: $"
         << (income - expenses - savings) / 100.0
         << endl;

    if (income > 0) {
        cout << "Savings Rate: "
             << (100.0 * savings / income)
             << "%" << endl;
    }
    }
    void BudgetManager::search_transactions(
    const string& keyword) const {

    bool found = false;

    cout << "\n--- Search Results ---" << endl;

    for (size_t i = 0; i < ledger_.size(); i++) {

        Transactions* t = ledger_[i];

        string description =
            t->get_description_of_transaction();

        string category = t->get_category();
        string date = t->get_date_of_transaction();
        string type = t->get_type();

        Savings* saving = dynamic_cast<Savings*>(t);

        if (description.find(keyword) != string::npos ||
            category.find(keyword) != string::npos ||
            date.find(keyword) != string::npos ||
            type.find(keyword) != string::npos ||
            (saving != nullptr &&
             saving->get_goal_name().find(keyword)
             != string::npos)) {

            cout << i + 1 << ". ";
            t->print_summary();

            found = true;
        }
    }

    if (!found) {
        cout << "No matching transactions found." << endl;
    }
    }
}
