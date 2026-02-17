
#ifndef OBJECTS_AND_CLASSES_1_MAIN_H
#define OBJECTS_AND_CLASSES_1_MAIN_H
#include <string>
#include <iostream>
#include <cstring>

class BankAccount {

public:
    BankAccount();
    BankAccount(std::string accountNumber, std::string accountHolderName, double balance);

    bool Deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            return true;
        }
        return false;
    };

    bool Withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            return true;
        }
        return false;
    };

    void SetBalance(double balance) {
        this->balance = balance;
    };
    void SetAccountNumber(std::string accountNumber) {
        this->accountNumber = accountNumber;
    };
    void SetAccountHolderName(std::string accountHolderName);

    double GetBalance() const {
        return balance;
    };
    std::string GetAccountNumber() const {
        return accountNumber;
    };
    std::string GetAccountHolderName() const;

    BankAccount(const BankAccount& other);
    BankAccount& operator=(const BankAccount& other);
    ~BankAccount();
    BankAccount& operator+=(double amount);
    BankAccount& operator-=(double amount);

    bool operator==(const BankAccount& other) const;
    bool operator<(const BankAccount& other) const;
    bool operator>(const BankAccount& other) const;

    static void printAccount(const BankAccount& account);
    static BankAccount createAccountFromInput();

private:
    std::string accountNumber;
    char* accountHolderName;
    double balance;
};
#endif
