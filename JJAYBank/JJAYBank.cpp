// JJAY Bank - CSCI 377 Team Project - Anthony Remolina & Cheickna Konte
#include <iostream>       // cout (printing)
#include <fstream>        // ifstream (opening files)
#include <string>         // string (text)
#include <vector>         // vector (list that grows)
#include <conio.h>        // Allows us to read keyboard input without display the actual character
#include <random>         // random number generator
#include <unordered_set>  // fast "have I seen this before?" list
#include <iomanip>        // setprecision (show cents)
#include <chrono>         // timing (stopwatch)
#include <algorithm>      // sort()
#include <cmath>          // llround (round to whole number)
#include <unordered_map>  // hash table for instant lookup
using namespace std;

struct Account {
	string customerID;    // from CSV, like CUST-0000001
	int cunyID;          // random 8 digit CUNY ID
	string firstName;
	string lastName;
	string ssn;
	string city;
	string state;
	string accountType;   // checking or savings
	double balance;      // money, as a number
};

//====================|
//   INSERTION SORT   |  
//====================|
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

// Prints accounts (As many times as its called, for ex Option 1 prints 5 accounts)
void printAccount(const Account& a) {
			string name = a.firstName + " " + a.lastName;
			string place = a.city + ", " + a.state;
			cout << left << "CUNY ID: " << a.cunyID << " | " << setw(18) << name << " | " << setw(19) << place << " | " << setw(8) << a.accountType << " | " << "$" << a.balance <<endl;	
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

// Search accounts one by one until the SSN matches
int searchBySSN(const vector<Account>& arr, const string& targetSSN) {
	auto removeHyphens = [](string s) {
		s.erase(remove(s.begin(), s.end(), '-'), s.end());
		return s;
		};

	string cleanTarget = removeHyphens(targetSSN);

	for (int k = 0; k < (int)arr.size(); k++) {
		string cleanStored = removeHyphens(arr[k].ssn);

		if (cleanStored == cleanTarget) {
			return k;
		}
	}
	return -1;
}

// Login using SSN input and find the matching account
string getMaskedSSN();
int loginBySSN(const vector<Account>& accounts) {
	string enteredSSN = getMaskedSSN();

	int index = searchBySSN(accounts, enteredSSN);

	if (index == -1) {
		cout << "Account not found." << endl;
	}
	else {
		cout << "Login successful!" << endl;
		cout << "Welcome, " << accounts[index].firstName << " " << accounts[index].lastName << endl;
		cout << "CUNY ID: " << accounts[index].cunyID << endl;
	}

	return index;
}

// Display the balance for the selected account
void checkBalance(const Account& account) {
	cout << "\nCurrent balance: $"
		<< account.balance << endl;
}
//===========================================
//Rewrites the entire CSV after every change |
//===========================================
void saveAccounts(const vector<Account>& accounts) {
	ofstream file("customers.csv");

	if (!file) {
		cout << "ERROR: Could not open customers.csv for saving!" << endl;
		return;
	}

	file << "customerID,firstName,lastName,ssn,city,state,accountType,balance\n";

	for (const Account& a : accounts) {
		file << a.customerID << ","
			<< a.firstName << ","
			<< a.lastName << ","
			<< a.ssn << ","
			<< a.city << ","
			<< a.state << ","
			<< a.accountType << ","
			<< fixed << setprecision(2) << a.balance << "\n";
	}

	file.close();
	cout << "Accounts saved successfully!" << endl << endl;
}

void deposit(Account& account, vector<Account>& accounts) {
	double amount;

	cout << "Enter deposit amount: $";
	cin >> amount;

	if (amount <= 0) {
		cout << "Invalid deposit amount." << endl;
		return;
	}

	account.balance += amount;
	saveAccounts(accounts);


	cout << "Deposit successful!" << endl;
	cout << "New balance: $" << account.balance << endl;
}

void withdraw(Account& account, vector<Account>& accounts) {
	double amount;

	cout << "Enter withdrawal amount: $";
	cin >> amount;

	if (amount <= 0) {
		cout << "Invalid withdrawal amount." << endl;
	}
	else if (amount > account.balance) {
		cout << "Insufficient funds." << endl;
	}
	else {
		account.balance -= amount;
		saveAccounts(accounts);
		cout << "Withdrawal successful!" << endl;
		cout << "New balance: $" << account.balance << endl;
	}
}

void transfer(Account& from, Account& to, vector<Account>& accounts) {
	double amount;

	if (&from == &to) {
		cout << "Cannot transfer to the same account." << endl;
		return;
	}

	cout << "Enter transfer amount: $";
	cin >> amount;

	if (amount <= 0) {
		cout << "Invalid amount." << endl;
	}
	else if (amount > from.balance) {
		cout << "Insufficient funds." << endl;
	}
	else {
		from.balance -= amount;
		to.balance += amount;
		saveAccounts(accounts);

		cout << "Transfer successful!" << endl;
		cout << "Your new balance: $" << from.balance << endl;
	}
}

void createAccount(vector<Account>& accounts) {
	Account newAccount;

	cout << "Enter first name: ";
	cin >> newAccount.firstName;

	cout << "Enter last name: ";
	cin >> newAccount.lastName;

	cout << "Enter city: ";
	cin >> newAccount.city;

	cout << "Enter state: ";
	cin >> newAccount.state;

	cout << "Enter account type (checking/savings): ";
	cin >> newAccount.accountType;

	cout << "Enter starting balance: $";
	cin >> newAccount.balance;

	newAccount.customerID = "NEW-" + to_string(accounts.size() + 1);
	newAccount.cunyID = 0;
	newAccount.ssn = "";

	accounts.push_back(newAccount);
	saveAccounts(accounts);

	cout << "\nAccount created successfully!" << endl;
	cout << "Customer ID: " << newAccount.customerID << endl;
	cout << "Balance: $" << newAccount.balance << endl;
}

void deleteAccount(vector<Account>& accounts) {
	int id;
	cout << "Enter CUNY ID to delete: ";
	cin >> id;

	int index = linearSearch(accounts, id);

	if (index == -1) {
		cout << "   - Account not found -   " << endl;
	}
	else {
		accounts.erase(accounts.begin() + index);
		saveAccounts(accounts);
		cout << "Account deleted successfully!" << endl;
	}
}

// Rule for sorting by CUNY ID: x goes before y if x's ID is smaller
bool compareByID(const Account& x, const Account& y) {
	return x.cunyID < y.cunyID;
}
//=====================|
//    BINARY SEARCH    |
//=====================|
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

//===============|
//    QUICKSORT  |
//===============|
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

//================|
//    RADIX SORT  |
//================|
void radixSort(vector<Account>& arr) {
	int n = (int)arr.size();
	if (n == 0) return;

	// 1. Turn every balance into whole cents (7344.35 -> 734435)
	vector<long long> cents(n);
	long long maxCents = 0;
	for (int i = 0; i < n; i++) {
		cents[i] = llround(arr[i].balance * 100);
		if (cents[i] > maxCents) maxCents = cents[i];   // remember the biggest
	}

	vector<Account> outA(n);       // temp list for accounts
	vector<long long> outC(n);     // temp list for cents

	// 2. One round per digit place: ones, tens, hundreds...
	for (long long place = 1; maxCents / place > 0; place *= 10) {
		int count[10] = { 0 };     // 10 buckets, digits 0-9

		// count how many accounts have each digit
		for (int i = 0; i < n; i++) {
			int digit = (cents[i] / place) % 10;
			count[digit]++;
		}
		// running total: tells us where each bucket ends
		for (int d = 1; d < 10; d++) {
			count[d] += count[d - 1];
		}
		// put each account in its spot (go backwards so ties stay in order)
		for (int i = n - 1; i >= 0; i--) {
			int digit = (cents[i] / place) % 10;
			count[digit]--;
			outA[count[digit]] = arr[i];
			outC[count[digit]] = cents[i];
		}
		arr.swap(outA);            // the sorted-by-this-digit list becomes the main list
		cents.swap(outC);
	}
}

// Read a key without displaying it
string getMaskedSSN() {
	string ssn = "";
	char ch;
	cout << "Enter SSN: ";

	while (true) {
		ch = _getch();
		if (ch == '\r') { //enter key
			break;
		}
		else if (ch == '\b') { // backspace key
			if (!ssn.empty()) {
				ssn.pop_back(); // Remove the last digit
				cout << "\b \b"; // Erase the last star from the screen

			}
		}
		else if (ch >= '0' && ch <= '9' && ssn.length() < 9) {
			ssn += ch;   // Store the actual digit
			cout << '*'; // Display a star instead
		}
	}
	cout << endl;
	return ssn;     // Return the actual ssn for account lookup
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

	//=====================|
    //     HASH TABLE      |
    //=====================|
	// built once at start up
	unordered_map<int, int> idTable;
	idTable.reserve(accounts.size());
	for (int i = 0; i < (int)accounts.size(); i++) {
		idTable[accounts[i].cunyID] = i;
	}

	// ----- MENU -----
	int choice = -1;
	while (choice != 0) {                      // keep showing the menu until user picks 0
		cout << endl << "************************* = JJAY BANK = **********************************" << endl;
		cout << "*    1. Show the first 5 accounts                                        *" << endl;
		cout << "*    2. Compare Sorts via Balance (Insertion vs Quick vs Radix)          *" << endl;
		cout << "*    5. Compare Searches via CUNY ID(Linear vs Binary vs Hash Table)     *" << endl;
		cout << "*    7. Login with SSN                                                   *" << endl;  // My SSN login feature
		cout << "*    8. Create Account                                                   *" << endl;  // Create account
		cout << "*    9. Delete Account                                                   *" << endl;  // Delete account
		cout << "*    0. Exit                                                             *" << endl;
		cout << "**************************************************************************" << endl;
		cout << "     Choose:";

		// Invalid input handling, if they typed letters instead.
		if (!(cin >> choice)) {                // if they typed letters instead of a number
			cin.clear();                       // reset the error
			cin.ignore(1000, '\n');            // throw away the bad input
			cout << "               -- Numbers only! Try again --               " << endl;
			choice = -1;
			continue;                          // back to the top of the menu
		}
		//===============================|
		//          OPTION 1             |
		//===============================|
		if (choice == 1) {
			for (int i = 0; i < 5; i++) {
				printAccount(accounts[i]);
			}
		}

		//===============================|
		//          OPTION 2             |
		//===============================|
		else if (choice == 2) {
			int n;
			cout << "How many accounts? (10000, 100000, or 1000000): ";
			if (!(cin >> n) || n < 1 || n >(int)accounts.size()) {       //Error handling if invalid number of accounts, ex -28
				cin.clear();
				cin.ignore(1000, '\n');
				cout << endl;
				cout << "                   -- Invalid selection! --               " << endl;
				continue;
			}

						cout << "\nSorting " << n << " accounts by Balance.......................................please wait..........." << endl;
						cout << "----------------------------------------------------------------------------------------------" << endl;

						//=====================================================|
						//   INSERTION SORT TIMING + TOO BIG NUMBER HANDLING   |  
						//=====================================================|
						if (n <= 10000) {       //Insertion sort LIMIT, because its O(n^2).                            
							vector<Account> a1(accounts.begin(), accounts.begin() + n);
							auto start = chrono::high_resolution_clock::now();
							insertionSort(a1);
							auto end = chrono::high_resolution_clock::now();
							double ms = chrono::duration<double, milli>(end - start).count();
							cout << "[] Insertion sort: " << ms << " milliseconds (O(n^2))" << endl;
						}
						else {
							cout << "[] Insertion sort: skipped (O(n^2) would take too long)" << endl;
						}
			
						//======================|
						//    QUICKSORT TIMING  |
						//======================|
						vector<Account> a2(accounts.begin(), accounts.begin() + n);
						auto start = chrono::high_resolution_clock::now();
						quickSort(a2, 0, n - 1);
						auto end = chrono::high_resolution_clock::now();
						double ms = chrono::duration<double, milli>(end - start).count();
						cout << "[] Quicksort:      " << ms << " milliseconds (O(n log n))" << endl;
			
			
						//========================|
						//    RADIX SORT TIMING   |
						//========================|
						vector<Account> a3(accounts.begin(), accounts.begin() + n);
						start = chrono::high_resolution_clock::now();
						radixSort(a3);
						end = chrono::high_resolution_clock::now();
						ms = chrono::duration<double, milli>(end - start).count();
						cout << "[] Radix sort:     " << ms << " milliseconds (O(d*n))" << endl;
			
						// Proof by printing the highest & lowest balance from the sorted list.
						cout << "\nHighest: "; printAccount(a3[n - 1]);
						cout << "Lowest:  "; printAccount(a3[0]);
						cout << "----------------------------------------------------------------------------------------------" << endl;
						cout << endl;
					}

		//===============================|
		//          OPTION 5             |
		//===============================|
		else if (choice == 5) {
			int target;
			cout << "\nEnter CUNY ID (example: 20663572): ";
			if (!(cin >> target)) {
				cin.clear();
				cin.ignore(1000, '\n');
				cout << "CUNY IDs are numbers only." << endl;
				continue;
			}
						//==========================|
						//    LINEAR SEARCH TIMING  |
						//==========================|
						auto start = chrono::high_resolution_clock::now();
						int linIndex = linearSearch(accounts, target);
						auto end = chrono::high_resolution_clock::now();
						double linUs = chrono::duration<double, micro>(end - start).count();

						//==========================|
						//    BINARY SEARCH TIMING  |
						//==========================|
						// ----- Binary search (on the list sorted by ID) -----
						start = chrono::high_resolution_clock::now();
						int binIndex = binarySearch(byID, target);
						end = chrono::high_resolution_clock::now();
						double binUs = chrono::duration<double, micro>(end - start).count();
			
						//==========================|
						//     HASH TABLE TIMING    |
						//==========================|
						start = chrono::high_resolution_clock::now();
						auto it = idTable.find(target);
						int hashIndex = (it != idTable.end()) ? it->second : -1;
						end = chrono::high_resolution_clock::now();
						double hashUs = chrono::duration<double, micro>(end - start).count();
			
						if (linIndex == -1 || binIndex == -1 || hashIndex == -1) {
							cout << "----------------------------------------------------------------------------------------------" << endl;
							cout << "|                                   -- No account found! --                                  |" << endl;
							cout << "----------------------------------------------------------------------------------------------" << endl;
						}
						else {
							cout << "----------------------------------------------------------------------------------------------" << endl;
							cout << "|                                     -- Student found! --                                   |" << endl;
							cout << "----------------------------------------------------------------------------------------------" << endl;
							printAccount(accounts[hashIndex]);
						}
						cout << "[] Linear search:     " << linUs << " microseconds" << endl;
						cout << "[] Binary search:     " << binUs << " microseconds" << endl;
						cout << "[] Hash table search: " << hashUs << " microseconds" << endl;
						cout << "----------------------------------------------------------------------------------------------" << endl << endl;
					}
			
		//===============================|
		//          OPTION 7             |
		//===============================|	
		else if (choice == 7) {
			int index = loginBySSN(accounts);

			if (index != -1) {
				int accountChoice = -1;

	while (accountChoice != 0) {
					cout << "\n===== ACCOUNT MENU =====" << endl;
					cout << "1. Check Balance" << endl;
					cout << "2. Deposit" << endl;
					cout << "3. Withdraw" << endl;
					cout << "4. Transfer" << endl;
					cout << "0. Logout" << endl;
					cout << "Choose: ";

					if (!(cin >> accountChoice)) {
						cin.clear();
						cin.ignore(1000, '\n');
						cout << "Please enter a number." << endl;
						accountChoice = -1;
						continue;
					}

					if (accountChoice == 1) {
						checkBalance(accounts[index]);
					}
					else if (accountChoice == 2) {
						deposit(accounts[index], accounts);
					}
					else if (accountChoice == 3) {
						withdraw(accounts[index], accounts);
					}
					else if (accountChoice == 4) {
						int targetID;
						cout << "Enter recipient CUNY ID: ";
						cin >> targetID;

						int recipientIndex = linearSearch(accounts, targetID);

						if (recipientIndex == -1) {
							cout << "Recipient account not found. Please check the CUNY ID." << endl;
						}
						else if (recipientIndex == index) {
							cout << "You cannot transfer money to your own account." << endl;
						}
						else {
							cout << "Recipient found: " << accounts[recipientIndex].firstName
								<< " " << accounts[recipientIndex].lastName
								<< " (CUNY ID: " << accounts[recipientIndex].cunyID << ")" << endl;
							transfer(accounts[index], accounts[recipientIndex], accounts);
						}
					}
					else if (accountChoice == 0) {
						cout << "Logged out." << endl;
					}
					else {
						cout << "Invalid choice." << endl;
					}
				}
			}
		}
		else if (choice == 8) {
			createAccount(accounts);
		}
		else if (choice == 9) {
			deleteAccount(accounts);
		}

		else if (choice != 0) {
			cout << "Invalid choice." << endl;
		}
	}
	cout << "                     - Goodbye -" << endl;
	return 0;
}