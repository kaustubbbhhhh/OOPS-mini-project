#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
using namespace std;

class Transaction {
protected:
    double amount;
    string note;
    string date;
public:
    Transaction(double amt, string n, string d)
        : amount(amt), note(n), date(d) {}

    virtual void display() = 0;
    virtual string toFile() = 0;

    double getAmount() { return amount; }
};

class Expense : public Transaction {
    string category;
public:
    Expense(double amt, string n, string d, string c)
        : Transaction(amt, n, d), category(c) {}

    void display() override {
        cout << "[Expense] Rs." << amount
             << " | Category: " << category
             << " | Note: " << note
             << " | Date: " << date << endl;
    }

    string toFile() override {
        return "E," + to_string(amount) + "," + note + "," + date + "," + category + "\n";
    }
};

class Income : public Transaction {
    string source;
public:
    Income(double amt, string n, string d, string s)
        : Transaction(amt, n, d), source(s) {}

    void display() override {
        cout << "[Income ] Rs." << amount
             << " | Source: " << source
             << " | Note: " << note
             << " | Date: " << date << endl;
    }

    string toFile() override {
        return "I," + to_string(amount) + "," + note + "," + date + "," + source + "\n";
    }
};

class Wallet {
    vector<Transaction*> list;

public:
    void operator+(Transaction* t) {
        list.push_back(t);
        cout << "Added Successfully!\n";
    }

    void showAll() {
        if (list.empty()) {
            cout << "No transactions available.\n";
            return;
        }
        for (auto t : list) {
            t->display();
        }
    }

    double getBalance() {
        double income = 0, exp = 0;
        for (auto t : list) {
            if (auto inc = dynamic_cast<Income*>(t))
                income += inc->getAmount();
            else if (auto ex = dynamic_cast<Expense*>(t))
                exp += ex->getAmount();
        }
        return income - exp;
    }

    void saveToFile() {
        ofstream fout("transactions.txt");
        for (auto t : list)
            fout << t->toFile();
        fout.close();
        cout << "Data Saved to transactions.txt\n";
    }

    void loadFromFile() {
        list.clear();
        ifstream fin("transactions.txt");
        if (!fin) {
            cout << "No previous data found.\n";
            return;
        }
        string type, amt, note, date, extra;
        while (getline(fin, type, ',')) {
            getline(fin, amt, ',');
            getline(fin, note, ',');
            getline(fin, date, ',');
            getline(fin, extra);

            if (type == "E")
                list.push_back(new Expense(stod(amt), note, date, extra));
            else
                list.push_back(new Income(stod(amt), note, date, extra));
        }
        fin.close();
        cout << "Data Loaded Successfully!\n";
    }
};

int main() {
    Wallet wallet;
    wallet.loadFromFile();

    int choice;
    while (true) {
        cout << "\n====== PERSONAL FINANCE TRACKER ======\n";
        cout << "1. Add Expense\n";
        cout << "2. Add Income\n";
        cout << "3. View All Transactions\n";
        cout << "4. Show Balance\n";
        cout << "5. Save & Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            double amt;
            string cat, note, date;
            cout << "Amount: "; cin >> amt;
            cout << "Category: "; cin >> cat;
            cout << "Note: "; cin >> note;
            cout << "Date (DD-MM-YYYY): "; cin >> date;
            wallet + new Expense(amt, note, date, cat);
        }
        else if (choice == 2) {
            double amt;
            string src, note, date;
            cout << "Amount: "; cin >> amt;
            cout << "Source: "; cin >> src;
            cout << "Note: "; cin >> note;
            cout << "Date (DD-MM-YYYY): "; cin >> date;
            wallet + new Income(amt, note, date, src);
        }
        else if (choice == 3) {
            wallet.showAll();
        }
        else if (choice == 4) {
            cout << "Current Balance = Rs." << wallet.getBalance() << endl;
        }
        else if (choice == 5) {
            wallet.saveToFile();
            break;
        }
        else {
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}
