# Personal Expense Tracker (C++)

A beginner-friendly console application for recording and reviewing personal expenses.

## Features

- Add an expense with a description, category, and amount.
- View all recorded expenses.
- Calculate the total amount spent.
- View totals for Food, Transport, Study, and Other.
- Save expenses to a local `expenses.txt` file.

## Concepts used

- C++ structures (`struct`)
- Vectors
- Functions
- Loops and `switch` statements
- Conditional statements
- Basic input validation
- File output with `ofstream`

## Requirements

- A C++ compiler (for example, g++ or MinGW)
- C++11 or newer

## How to run

### Windows (MinGW)

Open a terminal in this folder and run:

```bash
g++ main.cpp -o expense_tracker
./expense_tracker
```

In Windows PowerShell, run the program with:

```powershell
.\expense_tracker.exe
```

### Linux / macOS

```bash
g++ main.cpp -o expense_tracker
./expense_tracker
```

## Example

```text
Welcome to Personal Expense Tracker!

========== PERSONAL EXPENSE TRACKER ==========
1. Add an expense
2. View all expenses
3. Show total expenses
4. Show expenses by category
5. Save expenses to file
6. Exit
Choose an option: 1
Description: Lunch
Category (Food, Transport, Study, Other): Food
Amount: 3.50
Expense added successfully!
```

## Note

This is an educational project. Expenses are stored in memory while the program is running. Use **Save expenses to file** before exiting if you want to keep a copy.
