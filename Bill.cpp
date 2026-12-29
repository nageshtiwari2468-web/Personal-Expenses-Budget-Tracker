#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <string>
#include <vector>
using namespace std;
const string TRANSACTIONS_FILE = "expenses.csv";
const string BUDGET_FILE = "budget.txt";
const string REPORT_FILE = "expense_report.txt";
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
// CSV helper: escape commas/quotes in text fields
string escapeCSV(const string& field)
{
    bool needsQuotes = (field.find(',') != string::npos || field.find('"') != string::npos || field.find('\n') != string::npos);
    if (!needsQuotes)
        return field;

    string escaped = "\"";
    for (char ch : field)
    {
        if (ch == '"')
            escaped += "\"\"";
        else
            escaped += ch;
    }
    escaped += "\"";
    return escaped;
}
// CSV helper: parse a single CSV line into columns
vector<string> parseCSVLine(const string& line)
{
    vector<string> fields;
    string current;
    bool inQuotes = false;

    for (size_t i = 0; i < line.size(); i++)
    {
        char ch = line[i];
        if (ch == '"')
        {
            if (inQuotes && i + 1 < line.size() && line[i + 1] == '"')
            {
                current += '"';
                i++;
            }
            else
            {
                inQuotes = !inQuotes;
            }
        }
        else if (ch == ',' && !inQuotes)
        {
            fields.push_back(current);
            current.clear();
        }
        else
        {
            current += ch;
        }
    }
    fields.push_back(current);
    return fields;
}
// Module 4: Load data from .csv and budget file
void loadFromFile(vector<Transaction>& transactions, double& monthlyBudget)
{
    transactions.clear();
    monthlyBudget = 3000.0; // Default budget
    ifstream budgetIn(BUDGET_FILE);
    if (budgetIn.is_open())
    {
        double savedBudget = 0.0;
        if (budgetIn >> savedBudget && savedBudget > 0.0)
        {
            monthlyBudget = savedBudget;
        }
        budgetIn.close();
    }
    ifstream fileIn(TRANSACTIONS_FILE);
    if (!fileIn.is_open())
    {
        cout << "[Info] No existing '" << TRANSACTIONS_FILE << "' found. Starting fresh (Default Budget: "
             << monthlyBudget << ").\n";
        return;
    }
    string line;
    bool isFirstLine = true;
    int loadedCount = 0;
    while (getline(fileIn, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;
        // Skip header row if present
        if (isFirstLine)
        {
            isFirstLine = false;
            if (line.rfind("date,", 0) == 0 || line.rfind("Date,", 0) == 0)
                continue;
        }
        vector<string> cols = parseCSVLine(line);
        if (cols.size() < 4)
            continue;
        Transaction t;
        t.date = cols[0];
        t.type = cols[1];
        t.category = cols[2];
        try
        {
            t.amount = stod(cols[3]);
        }
        catch (...)
        {
            continue;
        }
        t.note = (cols.size() >= 5) ? cols[4] : "";
        if (t.amount > 0.0 && (t.type == "income" || t.type == "Income" || t.type == "expense" || t.type == "Expense"))
        {
            transactions.push_back(t);
            loadedCount++;
        }
    }
    fileIn.close();
    cout << "[File] Loaded " << loadedCount << " records from '" << TRANSACTIONS_FILE
         << "' | Monthly Budget: " << monthlyBudget << "\n";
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
// Helper to write report text to any output stream (cout or file)
void writeReportContent(ostream& out, const vector<Transaction>& transactions, double monthlyBudget)
{
    double totalIncome = 0.0, totalExpense = 0.0;
    calculateTotalsFromTransactions(transactions, totalIncome, totalExpense);
    double netBalance = totalIncome - totalExpense;

    map<string, double> expenseByCategory;
    map<string, double> incomeByCategory;
    map<string, int> countByCategory;

    for (const auto& t : transactions)
    {
        countByCategory[t.category]++;
        if (t.type == "expense" || t.type == "Expense")
            expenseByCategory[t.category] += t.amount;
        else if (t.type == "income" || t.type == "Income")
            incomeByCategory[t.category] += t.amount;
    }
    out << fixed << setprecision(2);
    out << "\n============================================\n";
    out << "         FINANCIAL SUMMARY REPORT           \n";
    out << "============================================\n";
    out << "Total Transactions : " << transactions.size() << "\n";
    out << "Total Income       : " << totalIncome << "\n";
    out << "Total Expense      : " << totalExpense << "\n";
    out << "Net Balance        : " << netBalance << "\n";
    out << "Monthly Budget     : " << monthlyBudget << "\n";
    out << "Budget Remaining   : " << (monthlyBudget - totalExpense) << "\n";
    out << "\n--- EXPENSE BREAKDOWN BY CATEGORY ---\n";
    if (expenseByCategory.empty())
    {
        out << "No expense records available.\n";
    }
    else
    {
        out << left << setw(18) << "Category" << setw(10) << "Txns" << right << setw(14) << "Expense\n";
        out << "------------------------------------------\n";
        for (const auto& entry : expenseByCategory)
        {
            out << left << setw(18) << entry.first
                << setw(10) << countByCategory[entry.first]
                << right << setw(14) << entry.second << "\n";
        }
    }
    out << "\n--- INCOME BREAKDOWN BY CATEGORY ---\n";
    if (incomeByCategory.empty())
    {
        out << "No income records available.\n";
    }
    else
    {
        out << left << setw(18) << "Category" << setw(10) << "Txns" << right << setw(14) << "Income\n";
        out << "------------------------------------------\n";
        for (const auto& entry : incomeByCategory)
        {
            out << left << setw(18) << entry.first
                << setw(10) << countByCategory[entry.first]
                << right << setw(14) << entry.second << "\n";
        }
    }
    out << "============================================\n";
}
// Module 4: Category-wise Summary & Reports
void showReports(const vector<Transaction>& transactions, double monthlyBudget)
{
    writeReportContent(cout, transactions, monthlyBudget);
    cout << "\nWould you like to export this report to '" << REPORT_FILE << "'? (y/n): ";
    char ch = 'n';
    cin >> ch;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (ch == 'y' || ch == 'Y')
    {
        ofstream reportOut(REPORT_FILE);
        if (!reportOut.is_open())
        {
            cout << "[Error] Could not create '" << REPORT_FILE << "'.\n";
            return;
        }
        writeReportContent(reportOut, transactions, monthlyBudget);
        reportOut.close();
        cout << "[Success] Report saved to '" << REPORT_FILE << "'.\n";
    }
}
// Module 4: Save records to .csv and budget file
void saveToFile(const vector<Transaction>& transactions, double monthlyBudget)
{
    ofstream fileOut(TRANSACTIONS_FILE);
    if (!fileOut.is_open())
    {
        cout << "[Error] Failed to open '" << TRANSACTIONS_FILE << "' for writing!\n";
        return;
    }
    fileOut << "date,type,category,amount,note\n";
    for (const auto& t : transactions)
    {
        fileOut << escapeCSV(t.date) << ","
                << escapeCSV(t.type) << ","
                << escapeCSV(t.category) << ","
                << fixed << setprecision(2) << t.amount << ","
                << escapeCSV(t.note) << "\n";
    }
    fileOut.close();
    ofstream budgetOut(BUDGET_FILE);
    if (budgetOut.is_open())
    {
        budgetOut << fixed << setprecision(2) << monthlyBudget << "\n";
        budgetOut.close();
    }
    cout << "[File] Saved " << transactions.size() << " records to '" << TRANSACTIONS_FILE
         << "' and budget (" << monthlyBudget << ") to '" << BUDGET_FILE << "'.\n";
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
                showReports(transactions, monthlyBudget);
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
