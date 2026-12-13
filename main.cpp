#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

struct Expense {
    string description;
    string category;
    double amount;
};

void showMenu() {
    cout << "\n========== PERSONAL EXPENSE TRACKER ==========\n";
    cout << "1. Add an expense\n";
    cout << "2. View all expenses\n";
    cout << "3. Show total expenses\n";
    cout << "4. Show expenses by category\n";
    cout << "5. Save expenses to file\n";
    cout << "6. Delete an expense\n";
    cout << "7. Exit\n";
    cout << "Choose an option: ";
}

void addExpense(vector<Expense>& expenses) {
    Expense newExpense;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Description: ";
    getline(cin, newExpense.description);

    cout << "Category (Food, Transport, Study, Other): ";
    getline(cin, newExpense.category);

    cout << "Amount: ";
    while (!(cin >> newExpense.amount) || newExpense.amount <= 0) {
        cout << "Please enter a valid amount greater than 0: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    expenses.push_back(newExpense);
    cout << "Expense added successfully!\n";
}

void viewExpenses(const vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "There are no expenses yet.\n";
        return;
    }

    cout << "\n---------------- YOUR EXPENSES ----------------\n";
    cout << left << setw(25) << "Description"
         << setw(18) << "Category"
         << right << setw(10) << "Amount" << '\n';
    cout << string(53, '-') << '\n';

    for (const Expense& expense : expenses) {
        cout << left << setw(25) << expense.description
             << setw(18) << expense.category
             << right << setw(10) << fixed << setprecision(2)
             << expense.amount << '\n';
    }
}

double calculateTotal(const vector<Expense>& expenses) {
    double total = 0;

    for (const Expense& expense : expenses) {
        total += expense.amount;
    }

    return total;
}

void showTotal(const vector<Expense>& expenses) {
    cout << "Total expenses: "
         << fixed << setprecision(2)
         << calculateTotal(expenses) << '\n';
}

void showCategorySummary(const vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "There are no expenses to summarize.\n";
        return;
    }

    string categories[] = {"Food", "Transport", "Study", "Other"};

    cout << "\n----------- EXPENSES BY CATEGORY -----------\n";

    for (const string& category : categories) {
        double subtotal = 0;

        for (const Expense& expense : expenses) {
            if (expense.category == category) {
                subtotal += expense.amount;
            }
        }

        cout << left << setw(15) << category
             << right << fixed << setprecision(2)
             << subtotal << '\n';
    }
}

void deleteExpense(vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "There are no expenses to delete.\n";
        return;
    }

    viewExpenses(expenses);
    cout << "Enter the expense number to delete (1-" << expenses.size() << "): ";

    size_t index;
    while (!(cin >> index) || index < 1 || index > expenses.size()) {
        cout << "Please enter a valid expense number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    expenses.erase(expenses.begin() + static_cast<long>(index - 1));
    cout << "Expense deleted successfully!\n";
}

void saveExpenses(const vector<Expense>& expenses) {
    ofstream file("expenses.txt");

    if (!file) {
        cout << "Could not open the file for saving.\n";
        return;
    }

    for (const Expense& expense : expenses) {
        file << expense.description << '|'
             << expense.category << '|'
             << expense.amount << '\n';
    }

    file.close();
    cout << "Expenses saved to expenses.txt\n";
}

int main() {
    vector<Expense> expenses;
    int choice;

    cout << "Welcome to Personal Expense Tracker!\n";

    do {
        showMenu();

        while (!(cin >> choice)) {
            cout << "Please enter a number from 1 to 7: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1:
                addExpense(expenses);
                break;
            case 2:
                viewExpenses(expenses);
                break;
            case 3:
                showTotal(expenses);
                break;
            case 4:
                showCategorySummary(expenses);
                break;
            case 5:
                saveExpenses(expenses);
                break;
            case 6:
                deleteExpense(expenses);
                break;
            case 7:
                cout << "Thank you for using Personal Expense Tracker. Goodbye!\n";
                break;
            default:
                cout << "Invalid option. Please choose from 1 to 7.\n";
        }

    } while (choice != 7);

    return 0;
}
