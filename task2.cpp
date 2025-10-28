#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

struct Account {
    string accountNumber;
    string name;
    string password;
    double balance;
    Account* next;
};

class BankSystem {
private:
    Account* head = nullptr;
    string dataFile = "accountsFile.txt";

    bool isUnique(const string& accNum) {
        Account* curr = head;
        while (curr) {
            if (curr->accountNumber == accNum) return false;
            curr = curr->next;
        }
        return true;
    }

    Account* findAccount(const string& accNum, const string& pass) {
        Account* curr = head;
        while (curr) {
            if (curr->accountNumber == accNum && curr->password == pass)
                return curr;
            curr = curr->next;
        }
        return nullptr;
    }

    void saveToFile() {
        ofstream out(dataFile);
        Account* curr = head;
        while (curr) {
            out << curr->accountNumber << "," << curr->name << "," << curr->password << "," << curr->balance << endl;
            curr = curr->next;
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in(dataFile);
        string line;
        while (getline(in, line)) {
            stringstream ss(line);
            string accNum, name, pass;
            double bal;
            getline(ss, accNum, ',');
            getline(ss, name, ',');
            getline(ss, pass, ',');
            ss >> bal;

            Account* acc = new Account{accNum, name, pass, bal, nullptr};
            if (!head) head = acc;
            else {
                Account* temp = head;
                while (temp->next) temp = temp->next;
                temp->next = acc;
            }
        }
        in.close();
    }

public:
    void start() {
        loadFromFile();
        int choice;
        while (true) {
            cout << "\n1. Add Account\n2. Search\n3. Deposit\n4. Withdraw\n5. Show All\n6. Exit\nChoice: ";
            cin >> choice;

            if (choice == 1) addAccount();
            else if (choice == 2) searchAccount();
            else if (choice == 3) deposit();
            else if (choice == 4) withdraw();
            else if (choice == 5) showAll();
            else if (choice == 6) break;
            else cout << "Invalid choice\n";
        }
    }

    void addAccount() {
        Account* acc = new Account;
        cout << "Account Number: ";
        cin >> acc->accountNumber;
        if (!isUnique(acc->accountNumber)) {
            cout << "Account number exists!\n";
            delete acc;
            return;
        }

        cin.ignore();
        cout << "Name: ";
        getline(cin, acc->name);
        cout << "Password: ";
        cin >> acc->password;
        cout << "Initial Balance: ";
        cin >> acc->balance;
        acc->next = nullptr;

        if (!head) head = acc;
        else {
            Account* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = acc;
        }

        cout << "Account created.\n";
        saveToFile();
    }

    void searchAccount() {
        string accNum, pass;
        cout << "Account Number: "; cin >> accNum;
        cout << "Password: "; cin >> pass;

        Account* acc = findAccount(accNum, pass);
        if (acc) {
            cout << "Name: " << acc->name << "\nBalance: " << acc->balance << endl;
        } else {
            cout << "Invalid account or password.\n";
        }
    }

    void deposit() {
        string accNum, pass;
        cout << "Account Number: "; cin >> accNum;
        cout << "Password: "; cin >> pass;

        Account* acc = findAccount(accNum, pass);
        if (acc) {
            double amt;
            cout << "Amount to deposit: ";
            cin >> amt;
            acc->balance += amt;
            cout << "Deposit successful.\n";
            saveToFile();
        } else {
            cout << "Invalid account or password.\n";
        }
    }

    void withdraw() {
        string accNum, pass;
        cout << "Account Number: "; cin >> accNum;
        cout << "Password: "; cin >> pass;

        Account* acc = findAccount(accNum, pass);
        if (acc) {
            double amt;
            cout << "Amount to withdraw: ";
            cin >> amt;
            if (amt <= acc->balance) {
                acc->balance -= amt;
                cout << "Withdrawn successfully.\n";
                saveToFile();
            } else {
                cout << "Not enough balance.\n";
            }
        } else {
            cout << "Invalid account or password.\n";
        }
    }

    void showAll() {
        Account* curr = head;
        while (curr) {
            cout << "\nAccount: " << curr->accountNumber
                 << "\nName: " << curr->name
                 << "\nBalance: " << curr->balance << endl;
            curr = curr->next;
        }
    }
};

int main() {
    BankSystem bank;
    bank.start();
    return 0;
}
