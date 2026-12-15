#include <iostream>
#include <typeinfo>

#include "utils.hpp"
#include "Banking.hpp"

using namespace std;

int main() {
    if (system("CLS")) {system("clear");}
    
    BankAccount AccountB("owner_a", "1234", 10000);

    SavingsAccount AccountS("owner_b", "1234", 1000);

    Wallet wallet;

    // bank account
    cout << "=== Bank Account ===\n";
    cout << "Balance at start: " << to_string(AccountB.getBalance()) << "\n";
    AccountB.deposit(200);
    cout << "Balance after deposit: " << to_string(AccountB.getBalance()) << "\n";
    AccountB.withdraw(200, "1234");
    cout << "Balance after withdrawal: " << to_string(AccountB.getBalance()) << "\n";
    transfer<SavingsAccount>(AccountB, AccountS, 100, "1234");
    cout << "Balance after transfer to savings account: " << to_string(AccountB.getBalance()) << "\n";

    cout << "attempt to withdraw with a wrong pin: ";
    try {AccountB.withdraw(200, "wrong pin"); cout << "No Error\n";}
    catch (const runtime_error& err) {cout << err.what() << "\n";}

    cout << "attempt to withdraw more than we have: ";
    try {AccountB.withdraw(AccountB.getBalance() + 1, "1234"); cout << "No Error\n";}
    catch (const runtime_error& err) {cout << err.what() << "\n";}

    cout << "attempt to deposit a negative ammount: ";
    try {AccountB.deposit(-1); cout << "No Error\n";}
    catch (const runtime_error& err) {cout << err.what() << "\n";}

    // savings account
    cout << "\n=== Savings Account ===\n";
    cout << "Balance at start: " << to_string(AccountS.getBalance()) << "\n";
    AccountS.addInterest();
    cout << "Balance after interest: " << to_string(AccountS.getBalance()) << "\n";
    AccountS.withdraw(100, "1234");
    cout << "Balance after withdrawal: " << to_string(AccountS.getBalance()) << "\n";

    cout << "attempt to withdraw more than half of the balance: ";
    try {AccountS.withdraw((AccountS.getBalance() / 2) + 1 , "1234"); cout << "No Error\n";}
    catch (const runtime_error& err) {cout << err.what() << "\n";}

    // wallet
    cout << "\n=== Wallet ===\n";
    cout << "Balance at start: " << to_string(wallet.getBalance()) << "\n";
    wallet.deposit(200);
    cout << "Balance after deposit: " << to_string(wallet.getBalance()) << "\n";
    transfer<Wallet>(AccountB, wallet, 100, "1234");
    cout << "Balance after transfer from bank account: " << to_string(wallet.getBalance()) << "\n";

    // type checking
    cout << "\n=== Type Checking ===\n";
    SavingsAccount temp("","");
    BankAccount* casted = dynamic_cast<BankAccount*>(&temp);
    if (casted == nullptr) {cout << "SavingsAccount doesn't inherit BankAccount\n";}
    else {cout << "SavingsAccount inherits BankAccount\n";}

    cout << "AccountS variable is of type: \"" << typeid(AccountS).name();
    if (typeid(AccountS) == typeid(SavingsAccount)) {cout << "\", which matches SavingsAccount class";}
    cout << "\n";

    cout << "\n\nPress any key to exit..."; getch();
    return 0;
}