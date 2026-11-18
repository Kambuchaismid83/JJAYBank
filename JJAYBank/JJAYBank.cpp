// JJAY Bank : CSCI 377 Team Project - Anthony Remolina & Cheickna Konte
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <random>
#include <unordered_set>
using namespace std;

struct Account {          //the structure. so each account will have each of the four variables.
    string id;            // from the csv file
    string cunyID;        //ID generated
    string name;          //name
    double balance;       // balance in double type for decimals.
};

int main() {
    vector<Account> accounts;        //creating a vector to store all the accounts that are read from the csv file.
    //////////////////////////
    random_device rd;                 //random ID generator 
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(10000000, 99999999);
    unordered_set<string> usedIDs;
    //////////////////////////
    ifstream file("bank_transactions.csv");  //opening the csv file to start reading the data.

    if (!file) {                                     //if the file can't open.
        cout << "Can't find the file!" << endl;
        return 1;
    }

    string line, id, balanceText;
    int skipped = 0;                         // here it counts how many rows have empty balance values, aka bad.

    getline(file, line); //here it reads the first line and skips it because it hasthe column names.

    while (getline(file, line, ',')) {    
        getline(file, id, ',');                // reads the customer ID, and stores the info in variable id, stops reading when reaches a comma.
        getline(file, line, ',');              // skips the birthday column
        getline(file, line, ',');              // skips the gender column.
        getline(file, line, ',');              // skips the city column.
        getline(file, balanceText, ',');       // reads the balance column.
        getline(file, line);                   // skips everything else on the row.

        Account a;                             // here a new account is created using the Account structure
        a.id = id;
        a.name = "Student " + id;

        try {                                 //string to double, so it tries to convert the string type of balance into a double type.
            a.balance = stod(balanceText);    // if it fails to convert, it'll skip that row and move to the next to avoid an error because the balance is empty.
        }
        catch (...) {
            skipped++;
            continue;
        }
        //////////////////////////
        string newID;

        do {
            newID = "JJAY-TEST-" + to_string(dist(gen));
        } while (usedIDs.count(newID));

        usedIDs.insert(newID);
        a.cunyID = newID;                     // saves the new ID inside the account.
        ///////////////////////////
        accounts.push_back(a);                // here it adds the finished account to the vector.
    }

    cout << "Accounts loaded: " << accounts.size() << endl;       //how many accounts were able to be loaded from the csv.
    cout << "Bad rows skipped: " << skipped << endl << endl;     //how many rows were skipped.


    for (int i = 0; i < 5 && i < accounts.size(); i++) {    //here it displays the first 5 accounts that were read from the csv.
        cout << accounts[i].cunyID << " | "
            << accounts[i].id << " | "
            << accounts[i].name << " | $"
            << accounts[i].balance << endl;
    }

    return 0;
}
