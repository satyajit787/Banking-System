#include <iostream>

using namespace std;

class BankAccount
{
protected:
    string accountHolderName;
    int accountNumber;
    double balance;

public:
    BankAccount()
    {
        accountHolderName = "Unknown";
        accountNumber = 0;
        balance = 0;
    };

    BankAccount(string accountHolderName, int accountNumber, double balance)
    {
        this->accountHolderName = accountHolderName;
        this->accountNumber = accountNumber;
        this->balance = balance;
    };

    void deposit(double amount)  
    {
        if (amount > 0)
        {
            balance += amount;
            cout << endl
                 << amount << " has successfully been deposited.";
        }
        else
        {
            cout << endl
                 << "Invalid amount.";
        }
    };

    virtual void withdraw(double amount)
    {
        if (amount > 0 && balance >= amount)
        {
            balance -= amount;
            cout << endl
                 << "You have successfully withdrew ₹" << amount;
        }
        else
        {
            cout << endl
                 << "Process failed due to insufficient balance.";
        }
    };

    double getBalance()
    {
        return balance;
    };

    virtual void displayAccountInfo() 
    {
        cout << endl;
        cout << "Account Holder Name: " << accountHolderName << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: ₹" << balance << endl
             << endl;
    }
};

class SavingsAccount : public BankAccount
{
protected:
    float interestRate;

public:
    SavingsAccount() : BankAccount()
    {
        interestRate = 2.5;
    };

    SavingsAccount(string accountHolderName, int accountNumber, double balance, float rate = 2.50) 
        : BankAccount(accountHolderName, accountNumber, balance), interestRate(rate) {}

    void calculateInterest()
    {
        double interest = balance * (interestRate / 100);  
        cout << "Interest Amount: ₹" << interest << endl
             << endl;
    }

    void displayAccountInfo() override  
    {
        cout << endl;
        cout << "Account Holder Name: " << accountHolderName << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Type: Savings Account" << endl;
        cout << "Balance: ₹" << balance << endl;
        cout << "Interest Rate: " << interestRate << "%" << endl
             << endl;
    };
};

class CheckingAccount : public BankAccount
{
protected:
    float overdraftLimit; 
    float availableLimit;
    float usedAmount;

public:
    CheckingAccount() : BankAccount()  
    {
        overdraftLimit = 20000;  
        availableLimit = overdraftLimit;
        usedAmount = 0;
    }

    CheckingAccount(string accountHolderName, int accountNumber, double balance, 
                    float odl = 20000, float ua = 0)  
        : BankAccount(accountHolderName, accountNumber, balance), 
          overdraftLimit(odl), usedAmount(ua) 
    {
        availableLimit = overdraftLimit - usedAmount;
    };

    void withdraw(double amount) override
    {
        if (amount > 0 && (balance + availableLimit) >= amount)
        {
            if (balance >= amount)
            {
                balance -= amount;
            }
            else
            {
                double overdraftNeeded = amount - balance;
                balance = 0;
                usedAmount += overdraftNeeded;
                availableLimit = overdraftLimit - usedAmount;
            }
            cout << endl
                 << "You have successfully withdrew ₹" << amount;
        }
        else
        {
            cout << endl
                 << "Process failed due to insufficient balance.";
        }
    };

    void checkOverdraft()  
    {
        availableLimit = overdraftLimit - usedAmount;
        cout << endl;
        cout << "Overdraft Limit: ₹" << overdraftLimit << endl;  
        cout << "Available Limit: ₹" << availableLimit << endl;
        cout << "Used Amount: ₹" << usedAmount << endl
             << endl;
    }

    void displayAccountInfo() override 
    {
        cout << endl;
        cout << "Account Holder Name: " << accountHolderName << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Type: Checking Account" << endl;
        cout << "Balance: ₹" << balance << endl;
        cout << "Overdraft Limit: ₹" << overdraftLimit << endl;
        cout << "Available Overdraft: ₹" << availableLimit << endl
             << endl;
    }
};

class FixedDepositAccount : public BankAccount
{
protected:
    int term;
    float interestRate;

public:
    FixedDepositAccount() : BankAccount()
    {
        term = 12;
        interestRate = 6.5;
    }

    FixedDepositAccount(string name, int number, double balance, int t, float rate = 6.5)
        : BankAccount(name, number, balance), term(t), interestRate(rate) {}

    void calculateInterest()
    {
        double interest = balance * (interestRate / 100) * (term / 12.0);
        cout << "\nFixed Deposit Interest for " << term << " months = ₹" << interest << endl
             << endl;
    }

    void displayAccountInfo() override 
    {
        cout << "\nAccount Holder Name: " << accountHolderName
             << "\nAccount Number: " << accountNumber
             << "\nAccount Type: Fixed Deposit"
             << "\nBalance: ₹" << balance
             << "\nFD Term (Months): " << term
             << "\nInterest Rate: " << interestRate << "%\n\n";
    }
};

int main()
{
   
    SavingsAccount saving("John Doe", 1001, 5000.0, 3.5);  
    CheckingAccount checking("Jane Smith", 1002, 2000.0, 5000); 
    FixedDepositAccount fd("Alice Johnson", 1003, 10000, 24, 7.0);
    
    while (true)
    {
        int choice;  
        double amount;

        cout << "1. Calculate Interest (Savings Account)" << endl;
        cout << "2. Withdraw from Checking Account" << endl;
        cout << "3. Deposit to Savings Account" << endl;
        cout << "4. Check Overdraft Status" << endl;
        cout << "5. Display Fixed Deposit Account Info" << endl;
        cout << "6. Display Savings Account Info" << endl;
        cout << "7. Display Checking Account Info" << endl;
        cout << "8. Exit" << endl;
        cout << "\nEnter your choice (1-8): ";
        cin >> choice;

        if (choice == 8)
        {
            cout << "Thank you for using our banking system!" << endl;
            break;
        }

        switch (choice)
        {
        case 1:
            cout << "\n--- Calculate Interest ---" << endl;
            saving.calculateInterest();
            break;

        case 2:
            cout << "\n--- Withdraw from Checking Account ---" << endl;
            cout << "Enter Withdraw Amount: ₹";
            cin >> amount;
            checking.withdraw(amount);
            break;

        case 3:
            cout << "\n--- Deposit to Savings Account ---" << endl;
            cout << "Enter Deposit Amount: ₹";
            cin >> amount;
            saving.deposit(amount); 
            break;

        case 4:
            cout << "\n--- Overdraft Status ---" << endl;
            checking.checkOverdraft();
            break;

        case 5:
            cout << "\n--- Fixed Deposit Account ---" << endl;
            fd.displayAccountInfo(); 
            fd.calculateInterest();
            break;

        case 6:
            cout << "\n--- Savings Account ---" << endl;
            saving.displayAccountInfo();  
            break;

        case 7:
            cout << "\n--- Checking Account ---" << endl;
            checking.displayAccountInfo();
            break;

        default:
            cout << "Invalid choice! Please try again." << endl;
            break;
        }
    }
    return 0;
}