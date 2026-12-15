#pragma once

#include <string>
#include <concepts>
#include <stdexcept>

#include "PasswordFuncs.hpp"

class BankAccount {
    public:
        BankAccount(const std::string& owner, const std::string& pin, const long double& balance = 0.0);

        const long double getBalance() const;

        bool checkPin(const std::string& pin) const;

        void deposit(const long double& amount);

        virtual void withdraw(const long double& amount, const std::string& pin);

    protected:
        long double _balance;

    private:
        std::string _pinHash;
        std::string _salt;
        std::string _owner;
};

class SavingsAccount : public BankAccount {
    public:
        SavingsAccount(const std::string& owner, const std::string& pin, const long double& balance = 0.0);

        void withdraw(const long double& amount, const std::string& pin) override;

        void addInterest();

    protected:
        static constexpr float _interest = 0.1f;
};

class Wallet {
    public:
        Wallet() = default;
        
        void deposit(const double& amount);
        
        const long double getBalance();

    private:
        long double _balance = 0.0;
};

template <typename type>
concept SupportsDeposit = requires(type obj, double amount) {
    {obj.deposit(amount)} -> std::same_as<void>;
};

template <SupportsDeposit tgtType>
void transfer(BankAccount& source, tgtType& target, const double& amount, const std::string& pin) {
    source.withdraw(amount, pin);
    target.deposit(amount);
}