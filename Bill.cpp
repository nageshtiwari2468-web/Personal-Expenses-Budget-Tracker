#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;
// Module 2: Transaction structure
struct Transaction
{
    string date;
    string type;     // "income" or "expense"
    string category;
    double amount;
    string note;
};
// Helper function to safely read a double
double readValidDouble(const string& prompt)
{
    double value;
    cout << prompt;
    while (!(cin >> value))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input! Please enter a valid number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}
// Helper function to calculate totals from transactions
void calculateTotalsFromTransactions(const vector<Transaction>& transactions, double& totalIncome, double& totalExpense)
{
    totalIncome = 0.0;
    totalExpense = 0.0;
    for (size_t i = 0; i < transactions.size(); i++)
    {
        if (transactions[i].type == "income" || transactions[i].type == "Income")
            totalIncome += transactions[i].amount;
        else if (transactions[i].type == "expense" || transactions[i].type == "Expense")
            totalExpense += transactions[i].amount;
    }
}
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
    while (true)
    {
        cout << "Enter transaction type (income/expense): ";
        cin >> t.type;
        if (t.type == "income" || t.type == "Income" || t.type == "expense" || t.type == "Expense")
            break;
        cout << "Invalid type! Please enter 'income' or 'expense'.\n";
    }
    cout << "Enter the category for the selected type: ";
    cin >> t.category;
    t.amount = readValidDouble("Enter transaction amount: ");
    while (t.amount <= 0)
    {
        cout << "Amount must be greater than 0!\n";
        t.amount = readValidDouble("Enter transaction amount: ");
    }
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
// Module 3: Budget & Savings Management Submenu
void manageBudgetAndSavings(const vector<Transaction>& transactions, double& monthlyBudget, double& monthlyIncome, double& savingTarget)
{
    double txIncome = 0.0, txExpense = 0.0;
    calculateTotalsFromTransactions(transactions, txIncome, txExpense);
    // Sync with transaction records if user hasn't manually set income
    if (monthlyIncome == 0.0 && txIncome > 0.0)
        monthlyIncome = txIncome;
    double currentExpense = txExpense;
    int subChoice = 0;
    do
    {
        cout << "\n===== BUDGET AND SAVING MANAGEMENT =====\n";
        cout << "Current Income: " << monthlyIncome
             << " | Budget: " << monthlyBudget
             << " | Recorded Expenses: " << currentExpense << "\n";
        cout << "----------------------------------------\n";
        cout << "1. Enter Monthly Income\n";
        cout << "2. Enter Monthly Budget\n";
        cout << "3. Set Saving Target\n";
        cout << "4. Calculate Remaining Budget\n";
        cout << "5. Calculate Saving\n";
        cout << "6. Budget Status Alert\n";
        cout << "7. Back to Main Menu\n";
        cout << "Enter Your Choice (1-7): ";
        if (!(cin >> subChoice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number between 1 and 7.\n";
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        switch (subChoice)
        {
            case 1:
            {
                double val = readValidDouble("Enter Monthly Income: ");
                if (val > 0)
                {
                    monthlyIncome = val;
                    cout << "Income Entered Successfully!\n";
                }
                else
                {
                    cout << "Invalid Income! Must be greater than 0.\n";
                }
                break;
            }
            case 2:
            {
                double val = readValidDouble("Enter Monthly Budget: ");
                if (val > 0 && (monthlyIncome == 0.0 || val <= monthlyIncome))
                {
                    monthlyBudget = val;
                    cout << "Budget Set Successfully!\n";
                }
                else
                {
                    cout << "Invalid Budget! (Must be > 0 and <= Monthly Income if set).\n";
                }
                break;
            }
            case 3:
            {
                double val = readValidDouble("Enter Saving Target: ");
                if (val > 0 && (monthlyIncome == 0.0 || val <= monthlyIncome))
                {
                    savingTarget = val;
                    cout << "Saving Target Set Successfully!\n";
                }
                else
                {
                    cout << "Invalid Saving Target! (Must be > 0 and <= Monthly Income if set).\n";
                }
                break;
            }
            case 4:
            {
                double val = readValidDouble("Enter Total Expenses (or enter same as recorded: " + to_string(currentExpense) + "): ");
                if (val < 0)
                {
                    cout << "Invalid Expense!\n";
                }
                else
                {
                    currentExpense = val;
                    double remainingBudget = monthlyBudget - currentExpense;
                    cout << "Remaining Budget: " << remainingBudget << "\n";
                }
                break;
            }
            case 5:
            {
                double saving = monthlyIncome - currentExpense;
                if (saving >= 0)
                    cout << "Total Saving: " << saving << "\n";
                else
                    cout << "Expenses Exceed Income! (Deficit: " << saving << ")\n";

                if (savingTarget > 0)
                {
                    if (saving >= savingTarget)
                        cout << "Saving Target Achieved!\n";
                    else
                        cout << "Saving Target Not Achieved! (Short by: " << (savingTarget - saving) << ")\n";
                }
                else
                {
                    cout << "No Saving Target set yet.\n";
                }
                break;
            }
            case 6:
            {
                if (currentExpense > monthlyBudget)
                    cout << "Alert: Budget Exceeded by " << (currentExpense - monthlyBudget) << "!\n";
                else if (currentExpense == monthlyBudget)
                    cout << "Budget Fully Used!\n";
                else
                    cout << "Budget Under Control! (" << (monthlyBudget - currentExpense) << " left)\n";
                break;
            }
            case 7:
                cout << "Returning to Main Menu...\n";
                break;
            default:
                cout << "Invalid Choice! Please select an option from 1 to 7.\n";
                break;
        }
    } while (subChoice != 7);
}
// Module 4: Category-wise Summary & Reports (Placeholder)
void showReports(const vector<Transaction>& transactions)
{
    double totalIncome = 0.0, totalExpense = 0.0;
    calculateTotalsFromTransactions(transactions, totalIncome, totalExpense);
    cout << "\n--- REPORTS & FILE STATUS ---\n";
    cout << "Total Records: " << transactions.size() << "\n";
    cout << "Total Income (from records): " << totalIncome << "\n";
    cout << "Total Expense (from records): " << totalExpense << "\n";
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
    double monthlyIncome = 0.0;
    double savingTarget = 0.0;
    // Program start hote hi purana data load karein
    loadFromFile(transactions, monthlyBudget);
    int choice = 0;
    do
    {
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
                manageBudgetAndSavings(transactions, monthlyBudget, monthlyIncome, savingTarget);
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
    } while (choice != 5);
    return 0;
}
