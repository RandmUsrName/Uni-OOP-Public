#include "Banking.hpp"

BankAccount::BankAccount(const std::string& owner, const std::string& pin, const long double& balance) : _owner(owner), _balance(balance) {
    std::string salt = pwUtils::hashFuncs::generateSalt();
    std::string saltedPinHash = pwUtils::hashFuncs::generateHash(pin + salt);

    _pinHash = saltedPinHash;
    _salt = salt;
}

const long double BankAccount::getBalance() const {return _balance;}

bool BankAccount::checkPin(const std::string& pin) const {
    std::string freshHash = pwUtils::hashFuncs::generateHash(pin + _salt);
    return (freshHash == _pinHash);
}

void BankAccount::deposit(const long double& amount) {
    if (amount > 0) {_balance += amount;}
    else {throw std::runtime_error("[BankAccount::deposit] Deposit amount must be > 0");}
}

void BankAccount::withdraw(const long double& amount, const std::string& pin) {
    if (!checkPin(pin)) {throw std::runtime_error("[BankAccount::withdraw] Wrong pin");}
    if (amount > _balance) {throw std::runtime_error("[BankAccount::withdraw] Withdrawal amount must be < balance");}
    if (amount <= 0) {throw std::runtime_error("[BankAccount::withdraw] Withdrawal amount must be > 0");}

    _balance -= amount;
}



SavingsAccount::SavingsAccount(const std::string& owner, const std::string& pin, const long double& balance) : BankAccount(owner, pin, balance) {}

void SavingsAccount::withdraw(const long double& amount, const std::string& pin) {
    if (amount > _balance / 2.0) {throw std::runtime_error("[SavingsAccount::withdraw] Withdrawal amount must be < half of account balance");}

    BankAccount::withdraw(amount, pin);
}

void SavingsAccount::addInterest() {_balance *= (1 + _interest);}



void Wallet::deposit(const double& amount) {
    if (amount <= 0) {throw std::invalid_argument("[Wallet::deposit] Deposit amount must be > 0");}
    _balance += amount;
}

const long double Wallet::getBalance() {return _balance;}