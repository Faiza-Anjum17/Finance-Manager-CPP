#include <iostream>
#include <cstdlib>
#include <string>
#include <vector>
#include <iomanip>
#include <map>
#include <windows.h>
using namespace std;

// Class to represent a financial transaction
class Transaction {
public:
    double amount;      // Amount of the transaction (e.g., 500.50)
    string category;    // Category of the transaction (e.g., "Salary", "Food")
    string type;        // Type of transaction ("Income" or "Expense")
    string date;        // Date of transaction in "YYYY-MM-DD" format

    // Constructor to initialize transaction data
    Transaction(double amt, string cat, string tp, string dt);
};

// Constructor implementation
Transaction::Transaction(double amt, string cat, string tp, string dt) {
    amount = amt;
    category = cat;
    type = tp;
    date = dt;
}

// Function to set console text color
void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

int main() {
    vector<Transaction> transactions; // Vector to store all transactions

    while (true) {
        system("cls"); // Clear screen for better readability

        // Display main menu in cyan
        setColor(11); // Cyan text
        cout << "\n=== Personal Finance Manager ===\n";
        cout << "1. Add Income\n";
        cout << "2. Add Expense\n";
        cout << "3. Show Balance\n";
        cout << "4. Show Report\n";
        cout << "5. Exit\n";
        setColor(15); // Reset to white
        cout << "Enter your choice: ";

        int choice;
        cin >> choice;

        // Validate user input for menu choice
        if (cin.fail() || choice < 1 || choice > 5) {
            setColor(12); // Red text for error
            cout << "Invalid choice! Please enter a number between 1 and 5.\n";
            setColor(15); // Reset to white
            system("pause");
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
            // Add Income
        case 1: {
            double amt;
            string cat, dt;

            cout << "Enter Amount: ";
            cin >> amt;
            if (amt <= 0) {
                setColor(12); // Red text
                cout << "Invalid amount! Please enter a positive value.\n";
                setColor(15); // Reset
                system("pause");
                break;
            }

            cout << "Enter category (e.g., Salary): ";
            cin.ignore(10000, '\n'); // Clear input buffer
            getline(cin, cat);

            cout << "Enter date (YYYY-MM-DD): ";
            getline(cin, dt);

            // Validate date format
            if (dt.size() != 10 || dt[4] != '-' || dt[7] != '-') {
                setColor(12); // Red text
                cout << "Invalid date format! Please use YYYY-MM-DD.\n";
                setColor(15); // Reset
                system("pause");
                break;
            }

            transactions.push_back(Transaction(amt, cat, "Income", dt));
            setColor(10); // Green text
            cout << "Income added successfully!\n";
            setColor(15); // Reset
            system("pause");
            break;
        }

              // Add Expense
        case 2: {
            double amt;
            string cat, dt;

            cout << "Enter Amount: ";
            cin >> amt;
            if (amt <= 0) {
                setColor(12); // Red text
                cout << "Invalid amount! Please enter a positive value.\n";
                setColor(15); // Reset
                system("pause");
                break;
            }

            // Calculate current balance
            double totalIncome = 0, totalExpense = 0;
            for (int i = 0; i < transactions.size(); i++) {
                if (transactions[i].type == "Income") {
                    totalIncome += transactions[i].amount;
                }
                else if (transactions[i].type == "Expense") {
                    totalExpense += transactions[i].amount;
                }
            }
            double currentBalance = totalIncome - totalExpense;

            // Check if expense is affordable
            if (amt > currentBalance) {
                setColor(12); // Red text
                cout << "Not enough balance! Expense not recorded.\n";
                setColor(15); // Reset
                system("pause");
                break;
            }

            cout << "Enter category (e.g., Food): ";
            cin.ignore(10000, '\n');
            getline(cin, cat);

            cout << "Enter date (YYYY-MM-DD): ";
            getline(cin, dt);

            // Validate date format
            if (dt.size() != 10 || dt[4] != '-' || dt[7] != '-') {
                setColor(12); // Red text
                cout << "Invalid date format! Please use YYYY-MM-DD.\n";
                setColor(15); // Reset
                system("pause");
                break;
            }

            transactions.push_back(Transaction(amt, cat, "Expense", dt));
            setColor(10); // Green text
            cout << "Expense added successfully!\n";
            setColor(15); // Reset
            system("pause");
            break;
        }

              // Show Balance
        case 3: {
            double totalIncome = 0, totalExpense = 0;

            // Calculate total income and expenses
            for (int i = 0; i < transactions.size(); i++) {
                if (transactions[i].type == "Income") {
                    totalIncome += transactions[i].amount;
                }
                else if (transactions[i].type == "Expense") {
                    totalExpense += transactions[i].amount;
                }
            }

            // Calculate balance
            double balance = totalIncome - totalExpense;

            // Display results with fixed decimal places
            setColor(14); // Yellow text
            cout << fixed << setprecision(2);
            cout << "\nTotal Income: " << totalIncome << "\n";
            cout << "Total Expense: " << totalExpense << "\n";
            cout << "Balance: " << balance << "\n";
            setColor(15); // Reset
            system("pause");
            break;
        }

              // Show Report
        case 4: {
            cout << fixed << setprecision(2);
            if (transactions.empty()) {
                setColor(12); // Red text
                cout << "No transactions available.\n";
                setColor(15); // Reset
            }
            else {
                // Calculate category-wise totals
                map<string, pair<double, double>> categoryTotals; // <category, <income, expense>>
                for (int i = 0; i < transactions.size(); i++) {
                    if (transactions[i].type == "Income") {
                        categoryTotals[transactions[i].category].first += transactions[i].amount;
                    }
                    else {
                        categoryTotals[transactions[i].category].second += transactions[i].amount;
                    }
                }
                setColor(14); // Yellow text
                cout << "\n=== Report ===\n";
                for (auto const& pair : categoryTotals) {
                    cout << pair.first << ": ";
                    if (pair.second.first > 0) {
                        cout << "Income = " << pair.second.first;
                        if (pair.second.second > 0) cout << ", ";
                    }
                    if (pair.second.second > 0) {
                        cout << "Expense = " << pair.second.second;
                    }
                    cout << "\n";
                }
                setColor(15); // Reset
            }
            system("pause");
            break;
        }

              // Exit program
        case 5: {
            setColor(10); // Green text
            cout << "Exiting...\n";
            setColor(15); // Reset
            return 0;
        }
        }
    }

    return 0;
}