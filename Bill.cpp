#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;
// Module 2: Transaction structure
struct Transaction
{
    string date;
    string type;
    string category;
    double amount;
    string note;
};
// Module 4: Load data from .csv (Placeholder)
void loadFromFile(vector<Transaction>& transactions, double& monthlyBudget)
{
    monthlyBudget = 3000.0; // Default budget
}
// Module 2: Add Income / Expense
void addTransaction(vector<Transaction>& transactions)
{
    Transaction t;
    cout << "\n--- ADD NEW TRANSACTION ---\n";
    cout << "Enter the date of your transaction (DD-MM-YYYY): ";
    cin >> t.date;
    cout << "Enter transaction type (income/expense): ";
    cin >> t.type;
    cout << "Enter the category for the selected type: ";
    cin >> t.category;
    cout << "Enter transaction amount: ";
    while (!(cin >> t.amount))
        {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid amount! Please enter a valid number: ";
    }
    // Clear remaining newline before using getline
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Please enter the note: ";
    getline(cin, t.note);
    transactions.push_back(t);
    cout << "TRANSACTION ADDED SUCCESSFULLY!\n";
}
// Module 2: View All Transactions
void viewTransactions(const vector<Transaction>& transactions) 
{
    cout << "\n--- VIEW ALL TRANSACTIONS ---\n";
    if (transactions.empty())
    {
        cout << "NO TRANSACTIONS FOUND!\n";
        return;
    }
    for (size_t i = 0; i < transactions.size(); i++) 
    {
        cout << "\nTransaction " << i + 1 << ":\n";
        cout << "Date: " << transactions[i].date << "\n";
        cout << "Type: " << transactions[i].type << "\n";
        cout << "Category: " << transactions[i].category << "\n";
        cout << "Amount: " << transactions[i].amount << "\n";
        cout << "Note: " << transactions[i].note << "\n";
    }
}
// Module 3: Budget & Savings Management (Placeholder)
void manageBudgetAndSavings(const vector<Transaction>& transactions, double& monthlyBudget)
{
    cout << "[Module 3] Budget & Savings selected (Current Budget: "
         << monthlyBudget << ", Records: " << transactions.size() << ").\n";
}

// Module 4: Category-wise Summary & Reports (Placeholder)
void showReports(const vector<Transaction>& transactions)
{
    cout << "[Module 4] Reports selected (" << transactions.size() << " records).\n";
}
// Module 4: Save records to .csv (Placeholder)
void saveToFile(const vector<Transaction>& transactions, double monthlyBudget)
{
    cout << "[Module 4] Saving " << transactions.size()
         << " records (Budget: " << monthlyBudget << ") and exiting...\n";
}
void displayMainMenu() 
{
    cout << "\n============================================\n";
    cout << "   PERSONAL EXPENSE & BUDGET TRACKER MENU   \n";
    cout << "============================================\n";
    cout << "1. Add Transaction (Income / Expense)\n";
    cout << "2. View All Transactions\n";
    cout << "3. Budget & Savings Management\n";
    cout << "4. Reports & File Status\n";
    cout << "5. Save & Exit\n";
    cout << "--------------------------------------------\n";
    cout << "Enter your choice (1-5): ";
}
int main()
{
    vector<Transaction> transactions;
    double monthlyBudget = 0.0;
    // Program start hote hi purana data load karein
    loadFromFile(transactions, monthlyBudget);
    int choice = 0;
    do {
        displayMainMenu();
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number between 1 and 5.\n";
            continue;
        }
        // Extra characters on the same line clear karein
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (choice) 
        {
            case 1:
                addTransaction(transactions);
                break;
            case 2:
                viewTransactions(transactions);
                break;
            case 3:
                manageBudgetAndSavings(transactions, monthlyBudget);
                break;
            case 4:
                showReports(transactions);
                break;
            case 5:
                saveToFile(transactions, monthlyBudget);
                cout << "Exited cleanly. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice! Please select an option from 1 to 5.\n";
                break;
        }
    }
        while (choice != 5);
    return 0;
}
