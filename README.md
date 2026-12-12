# ATM System

A simple console ATM program written in C++ for Windows.

A client logs in with an account number and password, then can withdraw money, deposit money, or check the balance. All data is saved in a text file.

## Features

- Login with account number and password
- Quick withdraw (20, 50, 100, 200, 400, 600, 800, 1000)
- Normal withdraw (amount must be a multiple of 5)
- Deposit
- Check balance
- Confirmation (Y/N) before each transaction
- Withdrawals cannot exceed the balance
- Data is saved in `Clients.txt`

## Main Menu

```
[1] Quick Withdraw
[2] Normal Withdraw
[3] Deposit
[4] Check Balance
[5] Logout
```

## How to Run

1. Download `atm_system.exe`.
2. Put `Clients.txt` in the same folder as the program.
3. Run `atm_system.exe`.

## Build from Source

```
g++ -std=c++17 -o atm_system.exe main.cpp
```

## Data File

Each line in `Clients.txt` is one client, with fields separated by `#//#`:

```
A150#//#1234#//#Mohamed Ahmed#//#0123456789#//#5000.0
```

(Account Number, PIN, Name, Phone, Balance)

## Technologies

- C++
- File handling, structs, vectors

## Author

Abdulrahman Ashour
