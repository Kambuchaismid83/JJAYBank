// JJAY Bank - CSCI 377 Team Project - Anthony Remolina & Cheickna Konte
#include <iostream>       // cout (printing)
#include <fstream>        // ifstream (opening files)
#include <string>         // string (text)
#include <vector>         // vector (list that grows)
#include <random>         // random number generator
#include <unordered_set>  // fast "have I seen this before?" list
#include <iomanip>        // setprecision (show cents)
#include <chrono>         // timing (stopwatch)
#include <algorithm>      // sort()
using namespace std;

struct Account {
    string customerID;    // from CSV, like CUST-0000001
    int cunyID;           // random 8 digit CUNY ID we generate (Cheickna's part)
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
int linearSearch(const vector<Account>& arr, int target) {
    for (int k = 0; k < (int)arr.size(); k++) {
        if (arr[k].cunyID == target) {
            return k;          // found it, return its position
        }
    }
    return -1;                 // went through everyone, not found
}

// Rule for sorting by CUNY ID: x goes before y if x's ID is smaller
bool compareByID(const Account& x, const Account& y) {
    return x.cunyID < y.cunyID;
}

// Binary search: list MUST be sorted by CUNY ID
int binarySearch(const vector<Account>& arr, int target) {
    int low = 0;                          // left edge of where it could be
    int high = (int)arr.size() - 1;       // right edge
    while (low <= high) {                 // while there's still a range left
        int mid = low + (high - low) / 2; // check the middle
        if (arr[mid].cunyID == target) {
            return mid;                   // found it
        }
        else if (arr[mid].cunyID < target) {
            low = mid + 1;                // too small, throw away left half
        }
        else {
            high = mid - 1;               // too big, throw away right half
        }
    }
    return -1;                            // range ran out, not found
}

// Merge two sorted halves: arr[left..mid] and arr[mid+1..right]
void merge(vector<Account>& arr, int left, int mid, int right) {
    vector<Account> temp;                      // empty pile to build the merged result
    int i = left;                              // pointer into the left half
    int j = mid + 1;                           // pointer into the right half

    while (i <= mid && j <= right) {           // while both halves still have cards
        if (arr[i].balance <= arr[j].balance) {
            temp.push_back(arr[i]);            // left card is smaller, take it
            i++;
        }
        else {
            temp.push_back(arr[j]);            // right card is smaller, take it
            j++;
        }
    }
    while (i <= mid) { temp.push_back(arr[i]); i++; }   // leftovers from left half
    while (j <= right) { temp.push_back(arr[j]); j++; }   // leftovers from right half

    for (int k = 0; k < (int)temp.size(); k++) {          // copy merged pile back
        arr[left + k] = temp[k];
    }
}

// Merge sort: split in half, sort each half, merge them
void mergeSort(vector<Account>& arr, int left, int right) {
    if (left >= right) return;                 // 0 or 1 account = already sorted
    int mid = left + (right - left) / 2;       // middle position
    mergeSort(arr, left, mid);                 // sort left half
    mergeSort(arr, mid + 1, right);            // sort right half
    merge(arr, left, mid, right);              // combine them
}

// Partition (CLRS): pivot = last element. Smaller/equal go left, bigger go right.
int partitionByBalance(vector<Account>& arr, int p, int r) {
    double pivot = arr[r].balance;        // pivot = last account's balance
    int i = p - 1;                        // end of the "smaller" zone
    for (int j = p; j < r; j++) {         // look at every account except the pivot
        if (arr[j].balance <= pivot) {
            i++;
            swap(arr[i], arr[j]);         // move it into the "smaller" zone
        }
    }
    swap(arr[i + 1], arr[r]);             // put the pivot right after the smaller zone
    return i + 1;                         // pivot's final spot (q)
}

// Quicksort: partition, then sort the left side and right side
void quickSort(vector<Account>& arr, int p, int r) {
    if (p < r) {
        int q = partitionByBalance(arr, p, r);
        quickSort(arr, p, q - 1);         // left of pivot
        quickSort(arr, q + 1, r);         // right of pivot
    }
}

int main() {
    vector<Account> accounts;

    // ----- Cheickna's ID generator -----
    mt19937 generator(377);   // fixed seed = same IDs every run
    uniform_int_distribution<int> distribution(10000000, 99999999);
    unordered_set<int> usedIDs;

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
        int newID;
        do {
            newID = distribution(generator);       // random 8-digit number
        } while (usedIDs.count(newID) > 0);        // try again if already used
        usedIDs.insert(newID);
        a.cunyID = newID;

        accounts.push_back(a);                    // add to the list
    }

    cout << fixed << setprecision(2);

    // Copy of the list sorted by CUNY ID (binary search needs this)
    vector<Account> byID = accounts;
    sort(byID.begin(), byID.end(), compareByID);

    // ----- MENU -----
    int choice = -1;
    while (choice != 0) {                      // keep showing the menu until user picks 0
        cout << endl << "===== JJAY BANK =====" << endl;
        cout << "1. Show first 5 accounts" << endl;
        cout << "2. Sort by balance (insertion sort, 10,000 accounts)" << endl;
		cout << "3. Search by CUNY ID (linear search)" << endl;
        cout << "4. Sort by balance (merge sort)" << endl;
        cout << "5. Search by CUNY ID (linear vs binary)" << endl;
        cout << "6. Sort by balance (quicksort)" << endl;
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
            int target;
            cout << "Enter CUNY ID (example: 20663572): ";
            if (!(cin >> target)) {                // typed letters instead of numbers
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "CUNY IDs are numbers only." << endl;
                continue;
            }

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

        else if (choice == 4) {
            // same 10,000 accounts as insertion sort, for a fair comparison
            vector<Account> sample(accounts.begin(), accounts.begin() + 10000);
            auto start = chrono::high_resolution_clock::now();
            mergeSort(sample, 0, (int)sample.size() - 1);
            auto end = chrono::high_resolution_clock::now();
            double ms = chrono::duration<double, milli>(end - start).count();
            cout << "Merge sort on 10,000 accounts: " << ms << " ms" << endl;

            // now ALL 1,000,000 (insertion sort could never do this in time)
            vector<Account> all = accounts;
            start = chrono::high_resolution_clock::now();
            mergeSort(all, 0, (int)all.size() - 1);
            end = chrono::high_resolution_clock::now();
            ms = chrono::duration<double, milli>(end - start).count();
            cout << "Merge sort on 1,000,000 accounts: " << ms << " ms" << endl;
            cout << "Lowest:  "; printAccount(all[0]);
            cout << "Highest: "; printAccount(all[all.size() - 1]);
        }

        else if (choice == 5) {
            int target;
            cout << "Enter CUNY ID (example: 20663572): ";
            if (!(cin >> target)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "CUNY IDs are numbers only." << endl;
                continue;
            }

            // Linear search on the normal list
            auto start = chrono::high_resolution_clock::now();
            int linIndex = linearSearch(accounts, target);
            auto end = chrono::high_resolution_clock::now();
            double linUs = chrono::duration<double, micro>(end - start).count();

            // Binary search on the sorted-by-ID list
            start = chrono::high_resolution_clock::now();
            int binIndex = binarySearch(byID, target);
            end = chrono::high_resolution_clock::now();
            double binUs = chrono::duration<double, micro>(end - start).count();

            if (linIndex == -1 || binIndex == -1) {
                cout << "No account found." << endl;
            }
            else {
                cout << "Found: "; printAccount(byID[binIndex]);
            }
            cout << "Linear search: " << linUs << " microseconds" << endl;
            cout << "Binary search: " << binUs << " microseconds" << endl;
        }

        else if (choice == 6) {
            vector<Account> sample(accounts.begin(), accounts.begin() + 10000);
            auto start = chrono::high_resolution_clock::now();
            quickSort(sample, 0, (int)sample.size() - 1);
            auto end = chrono::high_resolution_clock::now();
            double ms = chrono::duration<double, milli>(end - start).count();
            cout << "Quicksort on 10,000 accounts: " << ms << " ms" << endl;

            vector<Account> all = accounts;
            start = chrono::high_resolution_clock::now();
            quickSort(all, 0, (int)all.size() - 1);
            end = chrono::high_resolution_clock::now();
            ms = chrono::duration<double, milli>(end - start).count();
            cout << "Quicksort on 1,000,000 accounts: " << ms << " ms" << endl;
            cout << "Lowest:  "; printAccount(all[0]);
            cout << "Highest: "; printAccount(all[all.size() - 1]);
        }

        else if (choice != 0) {
            cout << "Invalid choice." << endl;
        }
    }
    cout << "Goodbye!" << endl;
    return 0;
}