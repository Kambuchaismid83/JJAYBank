// JJAY Bank - CSCI 377 Team Project - Anthony Remolina & Cheickna Konte
#include <iostream>       // cout (printing)
#include <fstream>        // ifstream (opening files)
#include <string>         // string (text)
#include <vector>         // vector (list that grows)
#include <random>         // random number generator
#include <unordered_set>  // fast "have I seen this before?" list
#include <iomanip>        // setprecision (show cents)
#include <chrono>         // timing (stopwatch)
using namespace std;

struct Account {
    string customerID;    // from CSV, like CUST-0000001
    string cunyID;        // random JJAY ID we generate (Cheickna's part)
    string firstName;
    string lastName;
    string ssn;
    string city;
    string state;
    string accountType;   // checking or savings
    double balance;       // money, as a number
};

// Insertion sort: sorts accounts from lowest to highest balance
void insertionSort(vector<Account>& arr) {
    for (int j = 1; j < (int)arr.size(); j++) {
        Account key = arr[j];          // the card we're placing
        int i = j - 1;                 // start comparing with the one before it
        while (i >= 0 && arr[i].balance > key.balance) {
            arr[i + 1] = arr[i];       // slide the bigger one right
            i--;                       // move left
        }
        arr[i + 1] = key;              // drop the key into its spot
    }
}

// Print one account on one line
void printAccount(const Account& a) {
    cout << a.cunyID << " | " << a.firstName << " " << a.lastName << " | "
        << a.city << ", " << a.state << " | " << a.accountType
        << " | $" << a.balance << endl;
}

// Linear search: check every account, one by one, until the CUNY ID matches
int linearSearch(const vector<Account>& arr, const string& target) {
    for (int k = 0; k < (int)arr.size(); k++) {
        if (arr[k].cunyID == target) {
            return k;          // found it, return its position
        }
    }
    return -1;                 // went through everyone, not found
}

int main() {
    vector<Account> accounts;

    // ----- Cheickna's ID generator -----
    mt19937 generator(377);   // fixed seed = same IDs every run
    uniform_int_distribution<int> distribution(10000000, 99999999);
    unordered_set<string> usedIDs;

    // ----- Open the CSV -----
    ifstream file("customers.csv");
    if (!file) {
        cout << "Can't find customers.csv!" << endl;
        return 1;
    }

    string header;
    getline(file, header);   // skip the first line (column names)

    // ----- Read every row -----
    Account a;
    string balanceText;
    while (getline(file, a.customerID, ',')) {   // col 1
        getline(file, a.firstName, ',');          // col 2
        getline(file, a.lastName, ',');           // col 3
        getline(file, a.ssn, ',');                // col 4
        getline(file, a.city, ',');               // col 5
        getline(file, a.state, ',');              // col 6
        getline(file, a.accountType, ',');        // col 7
        getline(file, balanceText);               // col 8 (last one, read to end of line)
        a.balance = stod(balanceText);            // text -> number

        // give this student a unique CUNY ID
        string newID;
        do {
            newID = "JJAY-TEST-" + to_string(distribution(generator));
        } while (usedIDs.count(newID) > 0);       // try again if already used
        usedIDs.insert(newID);
        a.cunyID = newID;

        accounts.push_back(a);                    // add to the list
    }

    cout << fixed << setprecision(2);

    // ----- MENU -----
    int choice = -1;
    while (choice != 0) {                      // keep showing the menu until user picks 0
        cout << endl << "===== JJAY BANK =====" << endl;
        cout << "1. Show first 5 accounts" << endl;
        cout << "2. Sort by balance (insertion sort, 10,000 accounts)" << endl;
        cout << "3. Search by CUNY ID (linear search)" << endl;
        cout << "0. Exit" << endl;
        cout << "Choose: ";

        if (!(cin >> choice)) {                // if they typed letters instead of a number
            cin.clear();                       // reset the error
            cin.ignore(1000, '\n');            // throw away the bad input
            cout << "Please type a number." << endl;
            choice = -1;
            continue;                          // back to the top of the menu
        }

        if (choice == 1) {
            for (int i = 0; i < 5; i++) {
                printAccount(accounts[i]);
            }
        }
        else if (choice == 2) {
            vector<Account> sample(accounts.begin(), accounts.begin() + 10000);
            auto start = chrono::high_resolution_clock::now();
            insertionSort(sample);
            auto end = chrono::high_resolution_clock::now();
            double ms = chrono::duration<double, milli>(end - start).count();

            cout << "Sorted 10,000 accounts in " << ms << " ms" << endl;
            cout << "Lowest:  "; printAccount(sample[0]);
            cout << "Highest: "; printAccount(sample[9999]);
        }
        else if (choice == 3) {
            string target;
            cout << "Enter CUNY ID (example: JJAY-TEST-20663572): ";
            cin >> target;

            auto start = chrono::high_resolution_clock::now();
            int index = linearSearch(accounts, target);
            auto end = chrono::high_resolution_clock::now();
            double ms = chrono::duration<double, milli>(end - start).count();

            if (index == -1) {
                cout << "No account found." << endl;
            }
            else {
                cout << "Found: "; printAccount(accounts[index]);
            }
            cout << "Search took " << ms << " ms" << endl;
        }
        else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    }
    cout << "Goodbye!" << endl;
    return 0;
}