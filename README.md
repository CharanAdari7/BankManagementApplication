# Bank Management Application — Version 2

A menu-driven C++ banking simulation built with object-oriented programming (OOP) and file handling.

## Features

1. Open a new account with an automatically generated account number.
2. Deposit money.
3. Withdraw money with insufficient-balance protection.
4. Check an account's balance and details.
5. Display all customer accounts.
6. Search for an account by account number.
7. View the complete transaction history for an account.
8. View a mini statement containing the latest five transactions.
9. Exit the application.

## OOP Design

- `BankAccount` represents one account. Its data members are private and are accessed through public member functions.
- `BankManagementSystem` manages account records, transactions, menu navigation, searching and file operations.
- `Transaction` represents a saved opening, deposit or withdrawal transaction.

## File Storage

The program uses two text files in its current working directory:

- `bank_accounts.txt` stores each account's number, customer name, account type and current balance.
- `transactions.txt` stores each transaction's account number, type, amount, resulting balance and timestamp.

Both files are created automatically when the program saves data. No database is used.

## Compile and Run

Requires GCC or another C++11-compatible compiler.

### Windows PowerShell

```powershell
g++ -std=c++11 Bank_Management_Application_V2.cpp -o BankManagementV2.exe
.\BankManagementV2.exe
```

### Linux / macOS

```bash
g++ -std=c++11 Bank_Management_Application_V2.cpp -o BankManagementV2
./BankManagementV2
```

Run the program from the folder where you want the two data files to be stored.

## Menu

```text
1. Open New Account
2. Deposit Money
3. Withdraw Money
4. Check Account Balance
5. Display All Accounts
6. Search Account
7. Transaction History
8. Mini Statement (Last 5 Transactions)
9. Exit
```

## Important Note

This is an academic learning project, not production banking software. Account and transaction files are plain text and are not encrypted. It does not implement authentication, authorization, secure networking, audit controls or banking-grade protections. Do not use real customer or financial data.

## Learning Outcomes

Classes and objects, encapsulation, vectors, searching, input validation, menu-driven programming, file input/output, transaction records and basic separation of responsibilities.
