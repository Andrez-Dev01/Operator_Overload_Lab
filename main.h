
#ifndef OBJECTS_AND_CLASSES_1_MAIN_H
#define OBJECTS_AND_CLASSES_1_MAIN_H
#include <string>
#include <iostream>
#include <cstring>

/**
 * BankAccount class to manage bank accounts with name, number, and balance.
 * Implements the Rule of Three due to dynamic memory allocation for name.
 */
class BankAccount {

public:
    // Default constructor
    BankAccount();
    
    // Parameterized constructor
    BankAccount(std::string accountNumber, std::string accountHolderName, double balance);

    /* This function will allow deposits to
     * perform true if successful. If the amount is
     * invalid, it will return false.
     */
    bool Deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            return true;
        }
        return false;
    };

    /* This bool function will allow withdraws to
     * perform true if successful. If the amount is
     * invalid or exceeds the balance, it will return false.
     */
    bool Withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            return true;
        }
        return false;
    };

    // Setters
    void SetBalance(double balance) {
        this->balance = balance;
    };
    void SetAccountNumber(std::string accountNumber) {
        this->accountNumber = accountNumber;
    };
    void SetAccountHolderName(std::string accountHolderName);

    // Getters
    double GetBalance() const {
        return balance;
    };
    std::string GetAccountNumber() const {
        return accountNumber;
    };
    std::string GetAccountHolderName() const;

    // Rule of Three: Copy Constructor
    BankAccount(const BankAccount& other);
    
    // Rule of Three: Assignment Operator
    BankAccount& operator=(const BankAccount& other);
    
    // Rule of Three: Destructor
    ~BankAccount();
    
    // Operator Overloading for balance manipulation
    BankAccount& operator+=(double amount);
    BankAccount& operator-=(double amount);

    // Operator Overloading for account comparison
    bool operator==(const BankAccount& other) const;
    bool operator<(const BankAccount& other) const;
    bool operator>(const BankAccount& other) const;

    // Static helper methods
    static void printAccount(const BankAccount& account);
    static BankAccount createAccountFromInput();

private:
    /* These are variables that the
     * user can't see, but we have them here
     * to manage account details
     */
    std::string accountNumber;
    char* accountHolderName;
    double balance;
};
#endif
