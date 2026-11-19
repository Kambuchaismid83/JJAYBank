// JJAY Bank - CSCI 377 Team Project - Anthony Remolina & Cheickna Konte
#include <iostream>       // cout (printing)
#include <fstream>        // ifstream (opening files)
#include <string>         // string (text)
#include <vector>         // vector (list that grows)
#include <random>         // random number generator
#include <unordered_set>  // fast "have I seen this before?" list
#include <iomanip>        // setprecision (show cents)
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

    // ----- Show it worked -----
    cout << "Accounts loaded: " << accounts.size() << endl << endl;
    cout << fixed << setprecision(2);
    for (int i = 0; i < 5; i++) {
        cout << accounts[i].cunyID << " | "
            << accounts[i].firstName << " " << accounts[i].lastName << " | "
            << accounts[i].city << ", " << accounts[i].state << " | "
            << accounts[i].accountType << " | $"
            << accounts[i].balance << endl;
    }
    return 0;
}