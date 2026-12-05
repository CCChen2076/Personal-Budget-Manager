#ifndef LEDGER_H
#define LEDGER_H
#include "Transactions.h"

struct LedgerEntry {
    Transactions* transaction_item;
    long long balance_after_transaction;
    LedgerEntry* next_entry;
    LedgerEntry* previous_entry;
};

class Ledger {
public:
    // Default constructor
    Ledger();

    // Destructor
    ~Ledger();

    // Adds a new transaction to the back of the ledger
    void add_to_back(Transactions* item);

    // Removes the last transaction from the ledger
    void remove_from_back();

    // Displays the current balance of the ledger
    void find_entry();

    // Displays the entire transaction history of the ledger
    void display_history();

    // Gets the current balance of the ledger
    long long get_current_balance() const;

    //  Gets the size of the ledger
    int get_size() const;

    //  Checks if the ledger is empty
    bool is_empty() const;

private:
    LedgerEntry* head_;
    LedgerEntry* tail_;
    int size_;
};

#endif
