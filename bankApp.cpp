#include <iostream>
#include <string>
using namespace std;

// Base Class
class Account {
protected:
    string name;
    int accountNumber;
    double balance;

    void checkLoanEligibility() {
        char choice;
        do {
            cout << "\nSelect Loan Type (H-Home, V-Vehicle, P-Personal, Q-Quit): ";
            cin >> choice;
            double requested;
            switch (toupper(choice)) {
                case 'H':
                    cout << "Enter requested Home Loan amount: ";
                    cin >> requested;
                    if (requested < 2 * balance)
                        cout << "Home Loan: Eligible\n";
                    else
                        cout << "Home Loan: Not Eligible\n";
                    break;
                case 'V':
                    cout << "Enter requested Vehicle Loan amount: ";
                    cin >> requested;
                    if (requested < balance / 2)
                        cout << "Vehicle Loan: Eligible\n";
                    else
                        cout << "Vehicle Loan: Not Eligible\n";
                    break;
                case 'P':
                    cout << "Enter requested Personal Loan amount: ";
                    cin >> requested;
                    if (requested < balance)
                        cout << "Personal Loan: Eligible\n";
                    else
                        cout << "Personal Loan: Not Eligible\n";
                    break;
                case 'Q':
                    cout << "Exiting loan eligibility check.\n";
                    break;
                default:
                    cout << "Invalid choice. Try again.\n";
            }
        } while (toupper(choice) != 'Q');
    }

public:
    Account(string n, int accNo, double bal) : name(n), accountNumber(accNo), balance(bal) {}

    void deposit(double amount) {
        balance += amount;
        cout << "Deposited: " << amount << " | New Balance: " << balance << endl;
    }

    void withdraw(double amount) {
        if (amount > balance)
            cout << "Insufficient balance!" << endl;
        else {
            balance -= amount;
            cout << "Withdrawn: " << amount << " | Remaining Balance: " << balance << endl;
        }
    }

    void display() {
        cout << "\nAccount Holder: " << name
             << "\nAccount Number: " << accountNumber
             << "\nCurrent Balance: " << balance << endl;
    }

    virtual void loanEligibility() = 0; 
    virtual ~Account() {}
};

// Derived Classes
class SavingAccount : public Account {
public:
    SavingAccount(string n, int accNo, double bal) : Account(n, accNo, bal) {}
    void loanEligibility() override { checkLoanEligibility(); }
};

class CurrentAccount : public Account {
public:
    CurrentAccount(string n, int accNo, double bal) : Account(n, accNo, bal) {}
    void loanEligibility() override { checkLoanEligibility(); }
};

class FixedAccount : public Account {
public:
    FixedAccount(string n, int accNo, double bal) : Account(n, accNo, bal) {}
    void loanEligibility() override { checkLoanEligibility(); }
};

// Main Function
int main() {
    Account* acc1 = new SavingAccount("Amulya", 1001, 6000);
    Account* acc2 = new CurrentAccount("Surabhi", 1002, 15000);
    Account* acc3 = new FixedAccount("Kushal", 1003, 25000);

    acc1->display();
    acc1->deposit(2000);
    acc1->withdraw(1000);
    acc1->loanEligibility();

    acc2->display();
    acc2->withdraw(2000);
    acc2->loanEligibility();

    acc3->display();
    acc3->deposit(5000);
    acc3->loanEligibility();

    delete acc1;
    delete acc2;
    delete acc3;

    return 0;
}
