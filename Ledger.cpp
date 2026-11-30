#include <iostream>
#include <string>
#include "Ledger.h"

using namespace std;

Ledger::Ledger() {
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

Ledger::~Ledger() {
    while (!is_empty()) {
        remove_from_back();
    }
}

// Adds a new transaction to the back of the ledger
void Ledger::add_to_back(Transactions* item) {
    LedgerEntry* new_entry = new LedgerEntry;
    new_entry->transaction_item = item;
    new_entry->balance_after_transaction = item->calculate_balance_effect(get_current_balance());
    new_entry->next_entry = nullptr;
    new_entry->previous_entry = tail_;
    if (head_ == nullptr) {
        head_ = new_entry;
    } 
    else {
        tail_->next_entry = new_entry;
    }
    tail_ = new_entry;
    ++size_;
}                                                              

    // Removes the last transaction from the ledger
void Ledger::remove_from_back() {
    if (is_empty()) {
        return;
    }

    LedgerEntry* entry_to_remove = tail_;
    tail_ = tail_->previous_entry;

    if (tail_ != nullptr) {
        tail_->next_entry = nullptr;
    } 
    else {
        head_ = nullptr;
    }

    delete entry_to_remove->transaction_item;
    delete entry_to_remove;
    size_--;
}

// Display the details of one specific transaction in your ledger.
void Ledger::find_entry() {
    if (is_empty()) {
        cout << "Ledger is empty." << endl;
        return;
    }

    string search_date;
    cout << "Enter the date of the transaction to find (YYYY-MM-DD): ";
    cin >> search_date;

    LedgerEntry* current_entry = head_;
    bool found = false;

    while (current_entry != nullptr) {
        if (current_entry->transaction_item->get_date_of_transaction() == search_date) {
            cout << "Date: " << current_entry->transaction_item->get_date_of_transaction() << ", "
                 << "Description: " << current_entry->transaction_item->get_description_of_transaction() << ", "
                 << "Amount: " << current_entry->transaction_item->get_amount_in_cents() / 100.0 << ", "
                 << "Balance After Transaction: " << current_entry->balance_after_transaction / 100.0 << endl;
            found = true;
        }
        current_entry = current_entry->next_entry;
    }

    if (!found) {
        cout << "No transaction found for the date: " << search_date << endl;
    }
}

// Displays the entire transaction history of the ledger
void Ledger::display_history() {
    LedgerEntry* current_entry = head_;
    while (current_entry != nullptr) {
        cout << "Date: " << current_entry->transaction_item->get_date_of_transaction() << ", "
             << "Description: " << current_entry->transaction_item->get_description_of_transaction() << ", "
             << "Amount: " << current_entry->transaction_item->get_amount_in_cents() / 100.0 << ", "
             << "Balance After Transaction: " << current_entry->balance_after_transaction / 100.0 << endl;
        current_entry = current_entry->next_entry;
    }
}

// Gets the current balance of the ledger
long long Ledger::get_current_balance() const {
    return (tail_ == nullptr) ? 0 : tail_->balance_after_transaction;
}

//  Gets the size of the ledger
int Ledger::get_size() const {
    return size_;
}

//  Checks if the ledger is empty
bool Ledger::is_empty() const {
    return head_ == nullptr;
}