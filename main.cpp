#include "bits/stdc++.h"

using namespace std;

class Helper {
public:
    static string getDate() {
        auto now = chrono::system_clock::now();
        time_t t = chrono::system_clock::to_time_t(now);
        tm *d = localtime(&t);
        string year = to_string(d->tm_year + 1900);
        string month = to_string(d->tm_mon + 1);
        if (month.size() == 1)month = '0' + month;
        string day = to_string(d->tm_mday);
        if (day.size() == 1)day = '0' + day;
        string date = year + '-' + month + '-' + day;
        return date;
    }

    static int showMenu(const vector<string> &choices) {
        cout << "\nMenu:\n";
        for (int ch = 0; ch < (int) choices.size(); ++ch) {
            cout << "\t" << ch + 1 << ": " << choices[ch] << "\n";
        }
        return readInt(1, choices.size());
    }

    static int readInt(int low, int high) {
        while (1) {
            cout << "\nEnter number in range " << low << " - " << high << ": ";
            int value;
            cin >> value;
            if (low <= value && value <= high)
                return value;
            cout << "ERROR: invalid number...Try again\n";
        }
    }

    static bool checkDate(const string &s) {
        // YYYY-MM-DD
        // 0123456789
        if (s.size() != 10 || s[4] != '-' || s[7] != '-')
            return 0;

        for (auto i: {0, 1, 2, 3, 5, 6, 8, 9})
            if (s[i] < '0' || s[i] > '9')
                return 0;
        int month = stoi(s.substr(5, 2));
        int day = stoi(s.substr(8, 2));
        if (month < 1 || month > 12) return 0;
        int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return day >= 1 && day <= daysInMonth[month - 1];
    }

    static string readDate() {
        string date;
        cout << "Enter date in format YYYY-MM-DD like : 2022-12-18 and 2001-05-04";
        for (int tries = 5; tries > 0; tries--) {
            cin >> date;
            if (checkDate(date))
                return date;
            else {
                cout << "ERROR: invalid number...Try again\n";
            }
        }
        cout << "you tried too many times , we will set current date\n";
        return getDate();

    }

};

class Income {
private:
    double amount;
    string source;
    string dateModified;
public:
    Income(double _amount, const string &_source, const string &_date = Helper::getDate())
            : amount(_amount), source(_source), dateModified(_date) {}

    double getAmount() { return amount; }

    string getSource() { return source; }

    string getDateModified() { return dateModified; }

    void updateAmount(double _amount) {
        amount += _amount;
        dateModified = Helper::getDate();
    }

    void display() {
        cout << "Amount = " << amount << "\t";
        cout << "Source = " << source << "\t";
        cout << "Last modification = " << dateModified << "\n";
    }
};

class Expense {
private:
    double amount;
    string category;
    string dateModified;
public:
    Expense(double _amount, const string &_category, const string &_date = Helper::getDate())
            : amount(_amount), category(_category), dateModified(_date) {}

    double getAmount() { return amount; }

    string getCategory() { return category; }

    string getDateModified() { return dateModified; }

    void updateAmount(double _amount) {
        amount += _amount;
        dateModified = Helper::getDate();
    }

    void display() {
        cout << "Amount = " << amount << "\t";
        cout << "Category = " << category << "\t";
        cout << "Last modification = " << dateModified << "\n";
    }
};

struct SearchResult {
    struct Record {
        string date;
        string name;
        double amount;

        bool operator<(const Record &other) const {
            if (this->date < other.date)return true;
            return 0;
        }
    };

    double totalAmount = 0;
    vector<Record> results;

};

class IncomeTracker {
private:
    vector<Income> incomes;
public:
    void addIncome() {
        double amount;
        string source;
        cout << "Enter Amount : ";
        cin >> amount;
        cin.ignore();
        cout << "Enter Source : ";
        getline(cin, source);
        incomes.push_back(Income(amount, source));
    }

    void updateIncome() {
        if (incomes.empty()) {
            cout << "You don't have any incomes\n";
            return;
        }
        int index = Helper::readInt(1, incomes.size());
        index--;
        double amount;
        cout << "Enter Amount : ";
        cin >> amount;
        auto &income = incomes[index];
        income.updateAmount(amount);
    }

    void eraseIncome() {
        if (incomes.empty()) {
            cout << "You don't have any incomes\n";
            return;
        }
        int index = Helper::readInt(1, incomes.size());
        index--;
        incomes.erase(incomes.begin() + index);
    }

    void getMyIncomes() {
        cout << "You have " << incomes.size() << " incomes\n";
        for (int g = 0; g < incomes.size(); g++) {
            cout << g + 1 << " : ";
            incomes[g].display();
            cout << "\n";
        }
    }


    SearchResult getRangeDetails(const string &L, const string &R, const string &source = "") {
        SearchResult result;
        for (int g = 0; g < incomes.size(); g++) {
            if (source.empty() || incomes[g].getSource() == source) {
                if (incomes[g].getDateModified() >= L && incomes[g].getDateModified() <= R) {
                    result.totalAmount += incomes[g].getAmount();
                    result.results.push_back(
                            {incomes[g].getDateModified(), incomes[g].getSource(), incomes[g].getAmount()});
                }
            }
        }
        return result;
    }

    void save(ofstream &out) {
        out << incomes.size() << "\n";
        for (auto &i: incomes)
            out << i.getAmount() << "\n" << i.getSource() << "\n" << i.getDateModified() << "\n";
    }

    void load(ifstream &in) {
        incomes.clear();
        int n;
        in >> n;
        for (int i = 0; i < n; i++) {
            double amount;
            string source, date;
            in >> amount;
            in.ignore();
            getline(in, source);
            getline(in, date);
            incomes.emplace_back(amount, source, date);
        }
    }


};


class ExpenseTracker {
private:
    vector<Expense> expenses;
public:
    pair<double, string> addExpense() {
        double amount;
        string category;
        cout << "Enter Amount : ";
        cin >> amount;
        cin.ignore();
        cout << "Enter Category : ";
        getline(cin, category);
        expenses.push_back(Expense(amount, category));
        return {amount, category};
    }

    void updateExpense() {
        if (expenses.empty()) {
            cout << "You don't have any expenses\n";
            return;
        }
        int index = Helper::readInt(1, expenses.size());
        index--;
        double amount;
        cout << "Enter Amount : ";
        cin >> amount;
        auto &expense = expenses[index];
        expense.updateAmount(amount);
    }

    void eraseExpense() {
        if (expenses.empty()) {
            cout << "You don't have any expenses\n";
            return;
        }
        int index = Helper::readInt(1, expenses.size());
        index--;
        expenses.erase(expenses.begin() + index);
    }

    void getMyExpenses() {
        cout << "You have " << expenses.size() << " expenses\n";
        for (int g = 0; g < expenses.size(); g++) {
            cout << g + 1 << " : ";
            expenses[g].display();
            cout << "\n";
        }
    }

    double getCategoryExpenses(const string &category) {
        double sum = 0;
        for (auto &expense: expenses)
            if (expense.getCategory() == category)
                sum += expense.getAmount();
        return sum;
    }

    map<string, double> getCategoryExpenses() {
        map<string, double> allCategories;
        for (auto &expense: expenses)
            allCategories[expense.getCategory()]
                    += expense.getAmount();
        return allCategories;
    }


    SearchResult getRangeDetails(const string &L, const string &R, const string &category = "") {
        SearchResult result;
        for (int g = 0; g < expenses.size(); g++) {
            if (category.empty() || expenses[g].getCategory() == category) {
                if (expenses[g].getDateModified() >= L && expenses[g].getDateModified() <= R) {
                    result.totalAmount += expenses[g].getAmount();
                    result.results.push_back(
                            {expenses[g].getDateModified(), expenses[g].getCategory(), expenses[g].getAmount()});
                }
            }
        }
        return result;
    }

    void save(ofstream &out) {
        out << expenses.size() << "\n";
        for (auto &e: expenses)
            out << e.getAmount() << "\n" << e.getCategory() << "\n" << e.getDateModified() << "\n";
    }

    void load(ifstream &in) {
        expenses.clear();
        int n;
        in >> n;
        for (int i = 0; i < n; i++) {
            double amount;
            string category, date;
            in >> amount;
            in.ignore();
            getline(in, category);
            getline(in, date);
            expenses.emplace_back(amount, category, date);
        }
    }


};


class BudgetTracker {
private:
    map<string, double> budgets;
public:
    void addOrUpdate() {
        double amount;
        string category;
        cout << "Enter Amount : ";
        cin >> amount;
        cin.ignore();
        cout << "Enter Category : ";
        getline(cin, category);
        budgets[category] = amount;
        cout << "Budget modified successfully\n";
    }

    void removeBudget() {
        string _category;
        cout << "Enter Category : ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, _category);
        if (!budgets.count(_category)) {
            cout << "You don't have budget for this category\n";
            return;
        }
        budgets.erase(_category);
        cout << "Budget removed successfully\n";
    }

    void getMyBudgets() {
        cout << "You have " << budgets.size() << " budgets\n";
        int g = 1;
        for (auto &[category, amount]: budgets) {
            cout << g++ << " : ";
            cout << category << "\t" << amount << "\n";
        }
    }

    int checkLimit(double _amount, const string &_category, string &notification) {
        if (!budgets.count(_category))
            return 0;
        double budget = budgets[_category];
        if (_amount > budget) {
            notification = "You have exceeded budget limit of " +
                           _category + ".\n" + "budget is : " + to_string(budget)
                           + " , Expense is : " + to_string(_amount) + ".\n";
            return 1;
        }
        double dangerLimit = floor(budget * 0.9);
        if (_amount >= dangerLimit) {
            notification = "You are close to budget limit of " +
                           _category + ".\n" + "budget is : " + to_string(budget)
                           + " , Expense is : " + to_string(_amount) + ".\n";
            return 1;
        }
        return 0;
    }

    void getWarnings(const map<string, double> &allCategories) {
        string notification;
        for (auto &budget: budgets) {
            string category = budget.first;
            if (allCategories.count(category)) {
                double amount = allCategories.at(category);
                if (checkLimit(amount, category, notification))
                    cout << notification;
            }
        }
    }

    void save(ofstream &out) {
        out << budgets.size() << "\n";
        for (auto &[category, amount]: budgets)
            out << category << "\n" << amount << "\n";
    }

    void load(ifstream &in) {
        budgets.clear();
        int n;
        in >> n;
        in.ignore();
        for (int i = 0; i < n; i++) {
            string category;
            double amount;
            getline(in, category);
            in >> amount;
            in.ignore();
            budgets[category] = amount;
        }
    }
};

class FinanceTracker {
private:
    IncomeTracker incomeTracker;
    ExpenseTracker expenseTracker;
    BudgetTracker budgetTracker;

    void loadDatabase() {
        ifstream in;
        in.open("incomes.txt");
        if (in) incomeTracker.load(in);
        in.close();

        in.open("expenses.txt");
        if (in) expenseTracker.load(in);
        in.close();

        in.open("budgets.txt");
        if (in) budgetTracker.load(in);
        in.close();
    }

    void saveDatabase() {
        ofstream out;

        out.open("incomes.txt");
        incomeTracker.save(out);
        out.close();

        out.open("expenses.txt");
        expenseTracker.save(out);
        out.close();

        out.open("budgets.txt");
        budgetTracker.save(out);
        out.close();
    }


    void userIncomes() {
        cout << "Welcome to incomes section\n";
        vector<string> choices = {"Show my incomes", "Add income", "Delete income", "Update income", "Back"};
        while (1) {
            int choice = Helper::showMenu(choices);
            if (choice == 1) {
                incomeTracker.getMyIncomes();
            } else if (choice == 2) {
                incomeTracker.addIncome();
            } else if (choice == 3) {
                cout << "if you want to show incomes first , Enter Y : ";
                char c;
                cin >> c;
                if (c == 'Y')
                    incomeTracker.getMyIncomes();
                incomeTracker.eraseIncome();
            } else if (choice == 4) {
                cout << "if you want to show incomes first , Enter Y : ";
                char c;
                cin >> c;
                if (c == 'Y')
                    incomeTracker.getMyIncomes();
                incomeTracker.updateIncome();
            } else
                return;
        }

    }

    void userExpenses() {
        cout << "Welcome to expenses section\n";
        vector<string> choices = {"Show my expenses", "Add expense", "Delete expense", "Update expense", "Back"};
        while (1) {
            int choice = Helper::showMenu(choices);
            if (choice == 1) {
                expenseTracker.getMyExpenses();
            } else if (choice == 2) {
                auto [amount, category] = expenseTracker.addExpense();
                double totalAmount = expenseTracker.getCategoryExpenses(category);
                string notification;
                if (budgetTracker.checkLimit(totalAmount, category, notification))
                    cout << notification;

            } else if (choice == 3) {
                cout << "if you want to show expenses first , Enter Y : ";
                char c;
                cin >> c;
                if (c == 'Y')
                    expenseTracker.getMyExpenses();
                expenseTracker.eraseExpense();
            } else if (choice == 4) {
                cout << "if you want to show expenses first , Enter Y : ";
                char c;
                cin >> c;
                if (c == 'Y')
                    expenseTracker.getMyExpenses();
                expenseTracker.updateExpense();
            } else
                return;
        }
    }

    void userBudgets() {
        cout << "Welcome to budgets section\n";
        vector<string> choices = {"Show my budgets", "Add or update budget", "Delete budget", "Get budget warnings",
                                  "Back"};
        while (1) {
            int choice = Helper::showMenu(choices);
            if (choice == 1) {
                budgetTracker.getMyBudgets();
            } else if (choice == 2) {
                budgetTracker.addOrUpdate();
            } else if (choice == 3) {
                cout << "if you want to show budgets first , Enter Y : ";
                char c;
                cin >> c;
                if (c == 'Y')
                    budgetTracker.getMyBudgets();
                budgetTracker.removeBudget();
            } else if (choice == 4) {
                auto temp = expenseTracker.getCategoryExpenses();
                budgetTracker.getWarnings(temp);
            } else
                return;
        }
    }


    void userReports() {
        cout << "Welcome to reports section\n";
        char c = 'Y';
        while (c == 'Y') {
            string L = "", R = "", source = "", category = "";
            cout << "if you want to choose specific income's source  , enter Y : ";
            cin >> c;
            if (c == 'Y')cin >> source;
            cout << "if you want to choose specific expense's category  , enter Y : ";
            cin >> c;
            if (c == 'Y')cin >> category;

            cout << "if you want to set specific range , enter Y : ";
            cin >> c;
            if (c == 'Y') {
                L = Helper::readDate();
                R = Helper::readDate();
                if (L > R)
                    swap(L, R);
                cout << "Results will be shown from " << L << " to " << R << ".\n";
            } else {
                L = "0000-00-00";
                R = "9999-99-99";
                cout << "Results will be shown for the full date range.\n";
            }


            SearchResult incomeResult = incomeTracker.getRangeDetails(L, R, source);
            SearchResult expenseResult = expenseTracker.getRangeDetails(L, R, category);
            printReport(incomeResult, expenseResult);
            cout << "\n===================\n";
            cout << "if you want to continue with reports enter Y :";
            cin >> c;
        }
    }

    void printReport(SearchResult &incomeResult, SearchResult &expenseResult) {
        cout << "Total Incomes : " << incomeResult.totalAmount << "\t" << "Number of Incomes : "
             << incomeResult.results.size() << "\n";
        cout << "Total Expenses : " << expenseResult.totalAmount << "\t" << "Number of Expenses : "
             << expenseResult.results.size() << "\n";
        cout << "Net balance : " << incomeResult.totalAmount - expenseResult.totalAmount << "\n";
        auto &incomes = incomeResult.results;
        auto &expenses = expenseResult.results;
        if (!incomes.empty())
            sort(incomes.begin(), incomes.end());
        if (!expenses.empty())
            sort(expenses.begin(), expenses.end());
        int i = 0, g = 0;
        while (i < incomes.size() && g < expenses.size()) {
            auto date = min(incomes[i].date,expenses[g].date);
            cout << "\t\t" << date << "\n";
            cout << "Incomes: \n";
            while (i < incomes.size() && incomes[i].date == date) {
                cout << incomes[i].name << " , " <<incomes[i].amount << "\n";
                i++;
            }
            cout << "Expenses: \n";
            while (g < expenses.size() && expenses[g].date == date) {
                cout << expenses[g].name << " , " << expenses[g].amount << "\n";
                g++;
            }
            cout << "\n";
        }
        while (i < incomes.size()) {
            auto date = incomes[i].date;
            cout << "\t\t" << date << "\n";
            cout << "Incomes: \n";
            while (i < incomes.size() && incomes[i].date == date) {
                cout << incomes[i].name << " , " <<incomes[i].amount << "\n";
                i++;
            }
            cout << "Expenses: \n";
            cout << "\n";
        }
        while (g < expenses.size()) {
            auto date = expenses[g].date;
            cout << "\t\t" << date << "\n";
            cout << "Incomes: \n";
            cout << "Expenses: \n";
            while (g < expenses.size() && expenses[g].date == date) {
                cout << expenses[g].name << " , " << expenses[g].amount << "\n";
                g++;
            }
            cout << "\n";
        }

    }

public:
    void start() {
        loadDatabase();
        vector<string> choices = {"Incomes", "Expenses", "Budgets", "Reports", "End"};
        while (1) {
            int choice = Helper::showMenu(choices);
            if (choice == 1)
                userIncomes();
            else if (choice == 2)
                userExpenses();
            else if (choice == 3)
                userBudgets();
            else if (choice == 4)
                userReports();
            else
                break;
        }
        saveDatabase();

    }
};

int main() {
    FinanceTracker app;
    app.start();
}
