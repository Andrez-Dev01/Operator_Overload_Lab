/* Andrez De La Torre
* Mcsci-272
* 2-15-2026
* Lab Activities: Operator Overloading & Rule of Three (Part 2)
* Building on Objects and Classes Lab (Part 2)
*/


#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include "main.h"

// Default constructor initializing with default values
BankAccount::BankAccount() {
    accountNumber = "";
    accountHolderName = new char[1];
    accountHolderName[0] = '\0';
    balance = 0.0;
}

// Parameterized constructor initializing with user-provided values
BankAccount::BankAccount(std::string accountNumber, std::string accountHolderName, double balance) {
    this->accountNumber = accountNumber;
    this->accountHolderName = new char[accountHolderName.length() + 1]; /
    strcpy(this->accountHolderName, accountHolderName.c_str());
    this->balance = balance;
}

// Copy constructor (Rule of Three) - creates a deep copy of the object
BankAccount::BankAccount(const BankAccount& other) {
    accountNumber = other.accountNumber;
    balance = other.balance;
    if (other.accountHolderName) {
        // Deep copy of the dynamic character array
        accountHolderName = new char[strlen(other.accountHolderName) + 1];
        strcpy(accountHolderName, other.accountHolderName);
    } else {
        accountHolderName = new char[1];
        accountHolderName[0] = '\0';
    }
}

// Assignment operator (Rule of Three) - handles self-assignment and performs deep copy
BankAccount& BankAccount::operator=(const BankAccount& other) {
    if (this != &other) { // Avoid self-assignment
        accountNumber = other.accountNumber;
        balance = other.balance;

        // Clean up existing memory before allocating new memory
        delete[] accountHolderName;
        if (other.accountHolderName) {
            accountHolderName = new char[strlen(other.accountHolderName) + 1];
            strcpy(accountHolderName, other.accountHolderName);
        } else {
            accountHolderName = new char[1];
            accountHolderName[0] = '\0';
        }
    }
    return *this;
}

// Destructor (Rule of Three) - releases dynamically allocated memory
BankAccount::~BankAccount() {
    delete[] accountHolderName;
}

void BankAccount::SetAccountHolderName(std::string accountHolderName) {
    delete[] this->accountHolderName;
    this->accountHolderName = new char[accountHolderName.length() + 1];
    strcpy(this->accountHolderName, accountHolderName.c_str());
}

std::string BankAccount::GetAccountHolderName() const {
    return std::string(accountHolderName);
}

// Overload += operator for depositing money
BankAccount& BankAccount::operator+=(double amount) {
    if (amount > 0) {
        balance += amount;  
    }
    return *this;  
}

// Overload -= operator for withdrawing money
BankAccount& BankAccount::operator-=(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;  
    }
    
    return *this;  
}

// Overload == operator to compare accounts by account number
bool BankAccount::operator==(const BankAccount& other) const {
    return accountNumber == other.accountNumber;  
}

// Overload < operator to compare accounts by balance
bool BankAccount::operator<(const BankAccount& other) const {
    return balance < other.balance;  
}

// Overload > operator to compare accounts by balance
bool BankAccount::operator>(const BankAccount& other) const {
    return balance > other.balance;  
}

// Displays account information to the console
void BankAccount::printAccount(const BankAccount& account) {
    std::cout << "Account Number: " << account.accountNumber << std::endl;
    std::cout << "Account Holder: " << account.accountHolderName << std::endl;
    std::cout << "Balance: $" << account.balance << std::endl;
}

// Static method to create a BankAccount object from user input
BankAccount BankAccount::createAccountFromInput() {
    std::string accountNumber, accountHolderName;
    double balance;

    std::cout << "Enter account number: ";
    std::cin >> accountNumber;
    std::cin.ignore(); // Consume newline character
    std::cout << "Enter account holder name: ";
    std::getline(std::cin, accountHolderName);
    std::cout << "Enter initial balance: ";
    std::cin >> balance;

    return BankAccount(accountNumber, accountHolderName, balance);  
}

// Helper function to find an account index by its account number
int findAccountIndex(const std::vector<BankAccount>& accounts, const std::string& accountNumber) {
    for (size_t i = 0; i < accounts.size(); ++i) {
        if (accounts[i].GetAccountNumber() == accountNumber) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int main() {

    std::vector<BankAccount> accounts;

    int menuChoice;
    std::string userAccountNumber;
    std::string userAccountHolderName;
    double amount;

    do {
        std::cout << "\n================================" << std::endl;
        std::cout << "  BANK ACCOUNT MANAGEMENT SYSTEM" << std::endl;
        std::cout << "================================" << std::endl;
        std::cout << "1. Create a new account (manual input)" << std::endl;
        std::cout << "2. Create account (using static function)" << std::endl;
        std::cout << "3. Deposit money (using += operator)" << std::endl;
        std::cout << "4. Withdraw money (using -= operator)" << std::endl;
        std::cout << "5. Display account information" << std::endl;
        std::cout << "6. Compare two accounts (using ==, <, >)" << std::endl;
        std::cout << "7. Update account holder name" << std::endl;
        std::cout << "8. Exit" << std::endl;
        std::cout << "--------------------------------" << std::endl;
        std::cout << "Enter your choice: ";
        std::cin >> menuChoice;

        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            menuChoice = 0;
        }

        switch (menuChoice) {
            case 1: {
                
                std::cout << "--------------------------------" << std::endl;
                std::cout << "Enter account number: ";
                std::cin >> userAccountNumber;
                std::cin.ignore();  
                std::cout << "Enter account holder name: ";
                std::getline(std::cin, userAccountHolderName);
                std::cout << "Enter initial balance: ";
                std::cin >> amount;

                if (amount >= 0) {
                    accounts.push_back(BankAccount(userAccountNumber, userAccountHolderName, amount));
                    std::cout << "Account created successfully." << std::endl;
                } else {
                    std::cout << "Invalid balance. Account not created." << std::endl;
                }
                break;
            }
            case 2: {
                
                std::cout << "--------------------------------" << std::endl;
                std::cout << "Creating account using static function..." << std::endl;
                BankAccount newAccount = BankAccount::createAccountFromInput();
                accounts.push_back(newAccount);
                std::cout << "\nAccount created successfully!" << std::endl;
                BankAccount::printAccount(newAccount);
                break;
            }
            case 3: {
                
                std::cout << "--------------------------------" << std::endl;
                std::cout << "Enter account number: ";
                std::cin >> userAccountNumber;

                int accountIndex = findAccountIndex(accounts, userAccountNumber);
                if (accountIndex >= 0) {
                    std::cout << "Enter amount to deposit: ";
                    std::cin >> amount;
                    if (amount > 0) {
                        accounts[accountIndex] += amount;
                        std::cout << "Deposit of $" << amount << " successful using += operator." << std::endl;
                        std::cout << "New balance: $" << accounts[accountIndex].GetBalance() << std::endl;
                    } else {
                        std::cout << "Invalid amount. Deposit must be positive." << std::endl;
                    }
                } else {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            }
            case 4: {
                
                std::cout << "--------------------------------" << std::endl;
                std::cout << "Enter account number: ";
                std::cin >> userAccountNumber;

                int accountIndex = findAccountIndex(accounts, userAccountNumber);
                if (accountIndex >= 0) {
                    std::cout << "Current balance: $" << accounts[accountIndex].GetBalance() << std::endl;
                    std::cout << "Enter amount to withdraw: ";
                    std::cin >> amount;

                    if (amount > 0) {
                        double balanceBeforeWithdrawal = accounts[accountIndex].GetBalance();
                        accounts[accountIndex] -= amount;

                        if (accounts[accountIndex].GetBalance() < balanceBeforeWithdrawal) {
                            std::cout << "Withdrawal of $" << amount << " successful using -= operator." << std::endl;
                            std::cout << "New balance: $" << accounts[accountIndex].GetBalance() << std::endl;
                        } else {
                            std::cout << "Insufficient funds. Withdrawal failed." << std::endl;
                        }
                    } else {
                        std::cout << "Invalid amount. Withdrawal must be positive." << std::endl;
                    }
                } else {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            }
            case 5: {
                
                std::cout << "--------------------------------" << std::endl;
                std::cout << "Enter account number: ";
                std::cin >> userAccountNumber;

                int accountIndex = findAccountIndex(accounts, userAccountNumber);
                if (accountIndex >= 0) {
                    BankAccount::printAccount(accounts[accountIndex]);
                } else {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            }
            case 6: {
                
                std::cout << "--------------------------------" << std::endl;
                if (accounts.size() < 2) {
                    std::cout << "Need at least 2 accounts to compare." << std::endl;
                    std::cout << "Current number of accounts: " << accounts.size() << std::endl;
                    break;
                }

                std::string firstAccountNumber, secondAccountNumber;
                std::cout << "Enter first account number: ";
                std::cin >> firstAccountNumber;
                std::cout << "Enter second account number: ";
                std::cin >> secondAccountNumber;

                int firstAccountIndex = findAccountIndex(accounts, firstAccountNumber);
                int secondAccountIndex = findAccountIndex(accounts, secondAccountNumber);

                if (firstAccountIndex >= 0 && secondAccountIndex >= 0) {
                    std::cout << "\n--- Comparison Results ---" << std::endl;

                    
                    if (accounts[firstAccountIndex] == accounts[secondAccountIndex]) {
                        std::cout << "✓ Accounts have the SAME account number." << std::endl;
                    } else {
                        std::cout << "✗ Accounts have DIFFERENT account numbers." << std::endl;
                    }

                    
                    std::cout << "\nBalance Comparison:" << std::endl;
                    if (accounts[firstAccountIndex] > accounts[secondAccountIndex]) {
                        std::cout << "Account " << firstAccountNumber << " has a HIGHER balance ($"
                                  << accounts[firstAccountIndex].GetBalance() << " > $"
                                  << accounts[secondAccountIndex].GetBalance() << ")" << std::endl;
                    } else if (accounts[firstAccountIndex] < accounts[secondAccountIndex]) {
                        std::cout << "Account " << secondAccountNumber << " has a HIGHER balance ($"
                                  << accounts[secondAccountIndex].GetBalance() << " > $"
                                  << accounts[firstAccountIndex].GetBalance() << ")" << std::endl;
                    } else {
                        std::cout << "Both accounts have the SAME balance ($"
                                  << accounts[firstAccountIndex].GetBalance() << ")" << std::endl;
                    }
                } else {
                    std::cout << "One or both accounts not found." << std::endl;
                }
                break;
            }
            case 7: {
                
                std::cout << "--------------------------------" << std::endl;
                std::cout << "Enter account number: ";
                std::cin >> userAccountNumber;

                int accountIndex = findAccountIndex(accounts, userAccountNumber);
                if (accountIndex >= 0) {
                    std::cout << "Current holder name: " << accounts[accountIndex].GetAccountHolderName() << std::endl;
                    std::cout << "Enter new account holder name: ";
                    std::cin.ignore();
                    std::getline(std::cin, userAccountHolderName);
                    accounts[accountIndex].SetAccountHolderName(userAccountHolderName);
                    std::cout << "Account holder name updated successfully." << std::endl;
                } else {
                    std::cout << "Account not found." << std::endl;
                }
                break;
            }
            case 8:
                std::cout << "--------------------------------" << std::endl;
                std::cout << "Thank you for using the Bank Account Management System!" << std::endl;
                std::cout << "Exiting program..." << std::endl;
                break;
            default:
                std::cout << "Invalid choice. Please select 1-8." << std::endl;
                break;
        }

        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    } while (menuChoice != 8);

    return 0;
}