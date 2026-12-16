#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>
#include <algorithm>
#include <ctime>

using namespace std;

// One customer account. Private data demonstrates encapsulation.
class BankAccount {
private:
    int accountNumber;
    string customerName;
    string accountType;
    double balance;

public:
    BankAccount() : accountNumber(0), balance(0.0) {}

    BankAccount(int number, const string& name, const string& type, double openingBalance)
        : accountNumber(number), customerName(name), accountType(type), balance(openingBalance) {}

    int getAccountNumber() const { return accountNumber; }
    string getCustomerName() const { return customerName; }
    string getAccountType() const { return accountType; }
    double getBalance() const { return balance; }

    bool deposit(double amount) {
        if (amount <= 0) return false;
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    void displayRow() const {
        cout << left << setw(14) << accountNumber
             << setw(25) << customerName.substr(0, 23)
             << setw(16) << accountType
             << right << setw(14) << fixed << setprecision(2) << balance << '\n';
    }

    void saveToFile(ofstream& file) const {
        file << accountNumber << '|'
             << customerName << '|'
             << accountType << '|'
             << fixed << setprecision(2) << balance << '\n';
    }

    static bool loadFromLine(const string& line, BankAccount& account) {
        stringstream data(line);
        string numberText, name, type, balanceText;

        if (!getline(data, numberText, '|') ||
            !getline(data, name, '|') ||
            !getline(data, type, '|') ||
            !getline(data, balanceText)) return false;

        try {
            int number = stoi(numberText);
            double amount = stod(balanceText);
            if (number <= 0 || amount < 0 || name.empty()) return false;
            account = BankAccount(number, name, type, amount);
            return true;
        } catch (...) {
            return false;
        }
    }
};

// A transaction is stored separately from the account's current balance.
struct Transaction {
    int accountNumber;
    string type;
    double amount;
    double balanceAfter;
    string timestamp;

    void saveToFile(ofstream& file) const {
        file << accountNumber << '|'
             << type << '|'
             << fixed << setprecision(2) << amount << '|'
             << balanceAfter << '|'
             << timestamp << '\n';
    }

    static bool loadFromLine(const string& line, Transaction& transaction) {
        stringstream data(line);
        string numberText, amountText, balanceText;

        if (!getline(data, numberText, '|') ||
            !getline(data, transaction.type, '|') ||
            !getline(data, amountText, '|') ||
            !getline(data, balanceText, '|') ||
            !getline(data, transaction.timestamp)) return false;

        try {
            transaction.accountNumber = stoi(numberText);
            transaction.amount = stod(amountText);
            transaction.balanceAfter = stod(balanceText);
            return true;
        } catch (...) {
            return false;
        }
    }
};

class BankManagementSystem {
private:
    vector<BankAccount> accounts;
    vector<Transaction> transactions;
    const string accountFile;
    const string transactionFile;
    const int firstAccountNumber;

    string currentTimestamp() const {
        time_t now = time(0);
        tm* localTime = localtime(&now);
        if (!localTime) return "Time unavailable";

        char buffer[32];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localTime);
        return string(buffer);
    }

    void loadAccounts() {
        ifstream input(accountFile.c_str());
        if (!input) return;

        string line;
        while (getline(input, line)) {
            BankAccount account;
            if (BankAccount::loadFromLine(line, account))
                accounts.push_back(account);
        }
    }

    void loadTransactions() {
        ifstream input(transactionFile.c_str());
        if (!input) return;

        string line;
        while (getline(input, line)) {
            Transaction transaction;
            if (Transaction::loadFromLine(line, transaction))
                transactions.push_back(transaction);
        }
    }

    bool saveAccounts() const {
        ofstream output(accountFile.c_str(), ios::trunc);
        if (!output) {
            cout << "\nERROR: Could not save account records to " << accountFile << ".\n";
            return false;
        }

        for (size_t i = 0; i < accounts.size(); ++i)
            accounts[i].saveToFile(output);

        return output.good();
    }

    bool recordTransaction(int accountNumber, const string& type,
                           double amount, double balanceAfter) {
        Transaction transaction;
        transaction.accountNumber = accountNumber;
        transaction.type = type;
        transaction.amount = amount;
        transaction.balanceAfter = balanceAfter;
        transaction.timestamp = currentTimestamp();

        ofstream output(transactionFile.c_str(), ios::app);
        if (!output) {
            cout << "\nERROR: Could not write transaction history.\n";
            return false;
        }

        transaction.saveToFile(output);
        output.close();

        if (!output.good()) {
            cout << "\nERROR: Transaction could not be saved.\n";
            return false;
        }

        transactions.push_back(transaction);
        return true;
    }

    int generateAccountNumber() const {
        int highest = firstAccountNumber - 1;
        for (size_t i = 0; i < accounts.size(); ++i)
            highest = max(highest, accounts[i].getAccountNumber());
        return highest + 1;
    }

    int findAccountIndex(int number) const {
        for (size_t i = 0; i < accounts.size(); ++i)
            if (accounts[i].getAccountNumber() == number)
                return static_cast<int>(i);
        return -1;
    }

    static string readRequiredText(const string& prompt) {
        string value;
        while (true) {
            cout << prompt;
            getline(cin, value);

            if (value.empty()) {
                cout << "This field cannot be empty. Please try again.\n";
            } else if (value.find('|') != string::npos) {
                cout << "Please do not use the | character. Try again.\n";
            } else {
                return value;
            }
        }
    }

    static double readPositiveAmount(const string& prompt) {
        double amount;
        while (true) {
            cout << prompt;
            if (cin >> amount && amount > 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return amount;
            }

            cout << "Enter a valid amount greater than zero.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    static int readAccountNumber(const string& prompt) {
        int number;
        while (true) {
            cout << prompt;
            if (cin >> number && number > 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return number;
            }

            cout << "Enter a valid positive account number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    void showAccountDetails(int index) const {
        const BankAccount& account = accounts[index];
        cout << "\n--------------- ACCOUNT DETAILS ---------------\n";
        cout << "Account number : " << account.getAccountNumber() << '\n';
        cout << "Customer name  : " << account.getCustomerName() << '\n';
        cout << "Account type   : " << account.getAccountType() << '\n';
        cout << fixed << setprecision(2);
        cout << "Current balance: Rs. " << account.getBalance() << '\n';
        cout << "------------------------------------------------\n";
    }

    void showTransactionTable(const vector<Transaction>& list) const {
        if (list.empty()) {
            cout << "No transactions found for this account.\n";
            return;
        }

        cout << left << setw(12) << "TYPE"
             << right << setw(14) << "AMOUNT (Rs.)"
             << setw(18) << "BALANCE (Rs.)"
             << "   " << "DATE & TIME\n";
        cout << string(78, '-') << '\n';

        for (size_t i = 0; i < list.size(); ++i) {
            cout << left << setw(12) << list[i].type
                 << right << setw(14) << fixed << setprecision(2) << list[i].amount
                 << setw(18) << list[i].balanceAfter
                 << "   " << list[i].timestamp << '\n';
        }
    }

public:
    BankManagementSystem()
        : accountFile("bank_accounts.txt"),
          transactionFile("transactions.txt"),
          firstAccountNumber(5001) {
        loadAccounts();
        loadTransactions();
    }

    void createAccount() {
        cout << "\n============== OPEN NEW ACCOUNT ==============\n";
        string name = readRequiredText("Customer name: ");
        string type = readRequiredText("Account type (Savings/Current): ");
        double openingBalance = readPositiveAmount("Opening deposit (Rs.): ");

        int number = generateAccountNumber();
        accounts.push_back(BankAccount(number, name, type, openingBalance));

        if (!saveAccounts()) {
            accounts.pop_back();
            return;
        }

        if (!recordTransaction(number, "OPENING", openingBalance, openingBalance)) {
            cout << "Account was saved, but its opening transaction could not be recorded.\n";
        }

        cout << "\nAccount created successfully!\n";
        cout << "Your new account number is: " << number << '\n';
    }

    void depositMoney() {
        cout << "\n================ DEPOSIT MONEY ================\n";
        if (accounts.empty()) {
            cout << "No accounts found. Open an account first.\n";
            return;
        }

        int number = readAccountNumber("Enter account number: ");
        int index = findAccountIndex(number);
        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }

        double amount = readPositiveAmount("Enter deposit amount (Rs.): ");
        accounts[index].deposit(amount);

        if (!saveAccounts()) {
            accounts[index].withdraw(amount);
            return;
        }

        recordTransaction(number, "DEPOSIT", amount, accounts[index].getBalance());
        cout << fixed << setprecision(2)
             << "\nDeposit successful! New balance: Rs. "
             << accounts[index].getBalance() << '\n';
    }

    void withdrawMoney() {
        cout << "\n================ WITHDRAW MONEY ================\n";
        if (accounts.empty()) {
            cout << "No accounts found. Open an account first.\n";
            return;
        }

        int number = readAccountNumber("Enter account number: ");
        int index = findAccountIndex(number);
        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }

        double amount = readPositiveAmount("Enter withdrawal amount (Rs.): ");
        if (!accounts[index].withdraw(amount)) {
            cout << "Withdrawal denied: amount is invalid or exceeds available balance.\n";
            cout << fixed << setprecision(2)
                 << "Available balance: Rs. " << accounts[index].getBalance() << '\n';
            return;
        }

        if (!saveAccounts()) {
            accounts[index].deposit(amount);
            return;
        }

        recordTransaction(number, "WITHDRAW", amount, accounts[index].getBalance());
        cout << fixed << setprecision(2)
             << "\nWithdrawal successful! Remaining balance: Rs. "
             << accounts[index].getBalance() << '\n';
    }

    void checkBalance() const {
        cout << "\n================ BALANCE INQUIRY ================\n";
        if (accounts.empty()) {
            cout << "No accounts found.\n";
            return;
        }

        int number = readAccountNumber("Enter account number: ");
        int index = findAccountIndex(number);
        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }

        showAccountDetails(index);
    }

    void displayAllAccounts() const {
        cout << "\n================ CUSTOMER ACCOUNTS ================\n";
        if (accounts.empty()) {
            cout << "No customer accounts found.\n";
            return;
        }

        cout << left << setw(14) << "ACCOUNT NO."
             << setw(25) << "CUSTOMER NAME"
             << setw(16) << "TYPE"
             << right << setw(14) << "BALANCE (Rs.)\n";
        cout << string(69, '-') << '\n';

        for (size_t i = 0; i < accounts.size(); ++i)
            accounts[i].displayRow();

        cout << string(69, '-') << '\n';
        cout << "Total accounts: " << accounts.size() << '\n';
    }

    void searchAccount() const {
        cout << "\n================ SEARCH ACCOUNT ================\n";
        int number = readAccountNumber("Enter account number to search: ");
        int index = findAccountIndex(number);

        if (index == -1) {
            cout << "No account found with number " << number << ".\n";
            return;
        }

        showAccountDetails(index);
    }

    void showTransactionHistory() const {
        cout << "\n================ TRANSACTION HISTORY ================\n";
        int number = readAccountNumber("Enter account number: ");

        if (findAccountIndex(number) == -1) {
            cout << "Account not found.\n";
            return;
        }

        vector<Transaction> accountTransactions;
        for (size_t i = 0; i < transactions.size(); ++i) {
            if (transactions[i].accountNumber == number)
                accountTransactions.push_back(transactions[i]);
        }

        cout << "Transactions for account " << number << ":\n";
        showTransactionTable(accountTransactions);
    }

    void showMiniStatement() const {
        cout << "\n================ MINI STATEMENT ================\n";
        int number = readAccountNumber("Enter account number: ");

        if (findAccountIndex(number) == -1) {
            cout << "Account not found.\n";
            return;
        }

        vector<Transaction> recent;
        for (size_t i = 0; i < transactions.size(); ++i) {
            if (transactions[i].accountNumber == number)
                recent.push_back(transactions[i]);
        }

        if (recent.empty()) {
            cout << "No transactions found for this account.\n";
            return;
        }

        size_t start = recent.size() > 5 ? recent.size() - 5 : 0;
        vector<Transaction> lastFive(recent.begin() + start, recent.end());

        cout << "Last " << lastFive.size() << " transaction(s) for account "
             << number << ":\n";
        showTransactionTable(lastFive);
    }

    void showMenu() const {
        cout << "\n\n";
        cout << "================================================\n";
        cout << "           BANK MANAGEMENT APPLICATION\n";
        cout << "================================================\n";
        cout << "  1. Open New Account\n";
        cout << "  2. Deposit Money\n";
        cout << "  3. Withdraw Money\n";
        cout << "  4. Check Account Balance\n";
        cout << "  5. Display All Accounts\n";
        cout << "  6. Search Account\n";
        cout << "  7. Transaction History\n";
        cout << "  8. Mini Statement (Last 5 Transactions)\n";
        cout << "  9. Exit\n";
        cout << "------------------------------------------------\n";
        cout << "  Enter your choice: ";
    }

    void run() {
        int choice = 0;
        cout << "Welcome to the Bank Management Application!\n";
        cout << "Loaded " << accounts.size() << " account(s) and "
             << transactions.size() << " transaction(s).\n";

        do {
            showMenu();

            if (!(cin >> choice)) {
                cout << "\nInvalid input. Enter a number from 1 to 9.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            switch (choice) {
                case 1: createAccount(); break;
                case 2: depositMoney(); break;
                case 3: withdrawMoney(); break;
                case 4: checkBalance(); break;
                case 5: displayAllAccounts(); break;
                case 6: searchAccount(); break;
                case 7: showTransactionHistory(); break;
                case 8: showMiniStatement(); break;
                case 9:
                    if (saveAccounts())
                        cout << "\nAccount records saved successfully.\n";
                    cout << "Thank you for using the Bank Management Application.\n";
                    break;
                default:
                    cout << "\nInvalid choice. Select an option from 1 to 9.\n";
            }
        } while (choice != 9);
    }
};

int main() {
    BankManagementSystem bank;
    bank.run();
    return 0;
}
