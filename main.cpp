#include <iostream>
#include <string>
#include "BudgetManager.h"
#include "Income.h"
#include "Expense.h"
#include "Savings.h"

using namespace std;

string prompt_date() {
    Transactions* validator = new Expense();
    string date;
    while (true) {
        cout << "Date (MM/DD/YYYY): ";
        getline(cin, date);
        if (validator->valid_date(date)) {
            break;
        }
        cout << "Invalid format. Please enter as MM/DD/YYYY (e.g., 12/03/2026)." << endl;
    }
    delete validator;
    return date;
}

int main() {
    BudgetManager manager;
    const string DATA_FILE = "budget_data.txt";

    if (manager.load_from_file(DATA_FILE)) {
        cout << "Loaded previous budget data from " << DATA_FILE << "." << endl;
    } else {
        cout << "Starting a new budget ledger." << endl;
    }

    int choice = 0;
    while (choice != 12) {
        cout << "\n=== Personal Finance Manager ===" << endl;
        cout << "1. Add Income" << endl;
        cout << "2. Add Expense" << endl;
        cout << "3. Edit Income or Expense" << endl;
        cout << "4. Delete Income or Expense" << endl;
        cout << "5. Add Savings Contribution" << endl;
        cout << "6. Set Category Budget Limit" << endl;
        cout << "7. View All Transactions" << endl;
        cout << "8. View Budget & Balance Summary" << endl;
        cout << "9. View Savings Goal Progress" << endl;
        cout << "10. View Monthly Financial Report" << endl;
        cout << "11. Search Transactions" << endl;
        cout << "12. Save & Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number 1-12." << endl;
            continue;
        }
        cin.ignore(10000, '\n');

        if (choice == 1) {
            double amount;
            string category, date, desc, source;
            char rec_input;

            cout << "Amount ($): ";
            cin >> amount;
            cin.ignore(10000, '\n');

            cout << "Category (e.g., Salary, Freelance): ";
            getline(cin, category);

            date = prompt_date();

            cout << "Description: ";
            getline(cin, desc);

            cout << "Source (e.g., Employer, Client): ";
            getline(cin, source);

            cout << "Is this a recurring income? (y/n): ";
            cin >> rec_input;
            cin.ignore(10000, '\n');

            bool is_recurring = (rec_input == 'y' || rec_input == 'Y');
            manager.add_transaction(new Income(amount, category, date, desc, source, is_recurring));
            cout << "Income recorded!" << endl;

        } else if (choice == 2) {
            double amount;
            string category, date, desc;
            char rec_input;

            cout << "Amount ($): ";
            cin >> amount;
            cin.ignore(10000, '\n');

            cout << "Category (e.g., Food, Rent, Utilities): ";
            getline(cin, category);

            date = prompt_date();

            cout << "Description: ";
            getline(cin, desc);

            cout << "Is this a recurring expense? (y/n): ";
            cin >> rec_input;
            cin.ignore(10000, '\n');

            bool is_recurring = (rec_input == 'y' || rec_input == 'Y');
            manager.add_transaction(new Expense(amount, category, date, desc, is_recurring));
            cout << "Expense recorded!" << endl;

        } else if (choice == 3) {
            if (manager.get_ledger_size() == 0) {
                cout << "No transactions available to edit." << endl;
                continue;
            }
            manager.print_all_transactions();

            size_t item_num;
            cout << "Enter the transaction number to edit: ";
            cin >> item_num;
            if (cin.fail() || item_num < 1 || item_num > manager.get_ledger_size()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid transaction number." << endl;
                continue;
            }
            cin.ignore(10000, '\n');

            size_t idx = item_num - 1;
            Transactions* target = manager.get_transaction(idx);
            string type = target->get_type();

            if (type != "INCOME" && type != "EXPENSE") {
                cout << "Only Income and Expense entries can be edited here." << endl;
                continue;
            }

            double amount;
            string category, date, desc, source = "";
            char rec_input;

            cout << "New Amount ($): ";
            cin >> amount;
            cin.ignore(10000, '\n');

            cout << "New Category: ";
            getline(cin, category);

            date = prompt_date();

            cout << "New Description: ";
            getline(cin, desc);

            if (type == "INCOME") {
                cout << "New Source: ";
                getline(cin, source);
                cout << "Is this a recurring income? (y/n): ";
            } else {
                cout << "Is this a recurring expense? (y/n): ";
            }
            cin >> rec_input;
            cin.ignore(10000, '\n');

            bool is_recurring = (rec_input == 'y' || rec_input == 'Y');
            if (manager.edit_income_or_expense(idx, amount, category, date, desc, source, is_recurring)) {
                cout << "Transaction updated!" << endl;
            } else {
                cout << "Failed to update transaction." << endl;
            }

        } else if (choice == 4) {
            if (manager.get_ledger_size() == 0) {
                cout << "No transactions available to delete." << endl;
                continue;
            }
            manager.print_all_transactions();

            size_t item_num;
            cout << "Enter the transaction number to delete: ";
            cin >> item_num;
            if (cin.fail() || item_num < 1 || item_num > manager.get_ledger_size()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid transaction number." << endl;
                continue;
            }
            cin.ignore(10000, '\n');

            size_t idx = item_num - 1;
            string type = manager.get_transaction(idx)->get_type();
            if (type != "INCOME" && type != "EXPENSE") {
                cout << "Only Income and Expense entries can be deleted here." << endl;
                continue;
            }

            if (manager.delete_transaction(idx)) {
                cout << "Transaction deleted!" << endl;
            } else {
                cout << "Failed to delete transaction." << endl;
            }

        } else if (choice == 5) {
            double amount, rate;
            string goal_name, date, desc;

            cout << "Amount ($): ";
            cin >> amount;
            cin.ignore(10000, '\n');

            cout << "Savings Goal Name (e.g., Emergency Fund, Travel): ";
            getline(cin, goal_name);

            date = prompt_date();

            cout << "Description: ";
            getline(cin, desc);

            cout << "Annual Interest Rate (e.g., 0.045 for 4.5% APY): ";
            cin >> rate;
            cin.ignore(10000, '\n');

            manager.add_transaction(new Savings(amount, goal_name, date, desc, rate));
            cout << "Savings contribution recorded!" << endl;

        } else if (choice == 6) {
            double limit;
            string category;

            cout << "Monthly budget limit ($): ";
            cin >> limit;
            cin.ignore(10000, '\n');

            cout << "Category name: ";
            getline(cin, category);

            manager.set_category_limit(category, limit);
            cout << "Budget limit updated!" << endl;

        } else if (choice == 7) {
            manager.print_all_transactions();

        } else if (choice == 8) {
            manager.print_budget_status();
        } else if (choice == 9) {
        
            string goal_name;
            double target;
        
            cout << "Savings goal name: ";
            getline(cin, goal_name);
        
            cout << "Target amount ($): ";
        
            if (!(cin >> target)) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid amount." << endl;
                continue;
            }
        
            cin.ignore(10000, '\n');
        
            manager.print_savings_progress(goal_name, target);
        
        } else if (choice == 10) {
        
            string month, year;
        
            cout << "Enter month (MM): ";
            getline(cin, month);
        
            cout << "Enter year (YYYY): ";
            getline(cin, year);
        
            manager.print_monthly_report(month, year);
        
        } else if (choice == 11) {
        
            string keyword;
        
            cout << "Enter search keyword: ";
            getline(cin, keyword);
        
            manager.search_transactions(keyword);
        
        } else if (choice == 12) {
        
            if (manager.save_to_file(DATA_FILE)) {
                cout << "Saved data to " << DATA_FILE
                     << ". Goodbye!" << endl;
            } else {
                cout << "Error saving data to "
                     << DATA_FILE << "." << endl;
            }
        
        } else {
            cout << "Please select an option between 1 and 12."
                 << endl;
        }
    }

    return 0;
}
