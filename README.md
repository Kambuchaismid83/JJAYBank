# JJAY Bank – CSCI 377 Team Project

**Team:** Anthony Remolina & Cheickna Konte
**Course:** CSCI 377 Computer Algorithms, John Jay College (Fall 2026)

## About
JJAY Bank is a terminal banking program that loads 1,000,000 customer accounts from a CSV file and gives each one a unique 8-digit CUNY ID. Users can log in with their SSN (hidden with stars) to check their balance, deposit, withdraw, and transfer money, and accounts can be created or deleted. The program also compares sorting and searching algorithms by timing them on the full dataset, so you can see Big-O differences with real numbers.

## Language & Requirements
- **Language:** C++
- **IDE:** Visual Studio 2026 on Windows (uses `conio.h` for the hidden SSN input, so it's Windows only)
- **Libraries:** C++ standard library only (`vector`, `fstream`, `chrono`, `random`, `unordered_map`, `unordered_set`, `algorithm`, `iomanip`, `cmath`)
- **Python 3** (optional): only needed to regenerate the data with `generate_customers.py`

## How to run
1. `customers.csv` is already in the JJAYBank folder (or run `python generate_customers.py` to make a fresh one).
2. Open `JJAYBank.slnx` in Visual Studio.
3. Set the top bar to **Release** and **x64**.
4. Press **Ctrl + F5** to build and run.

## Sample input and output
**Compare sorts (option 2, 1,000,000 accounts):**

    Choose: 2
    How many accounts? (10000, 100000, or 1000000): 1000000
    [] Insertion sort: skipped (O(n^2) would take too long)
    [] Quicksort:      1714.10 milliseconds
    [] Radix sort:     1336.18 milliseconds

**Compare searches (option 5, an ID that doesn't exist):**

    Choose: 5
    Enter CUNY ID (example: 20663572): 11111111
    -- No account found! --
    [] Linear search:     8886.00 microseconds
    [] Binary search:     7.90 microseconds
    [] Hash table search: 1.40 microseconds

**Login (option 7):** enter SSN `736321314` (shown as `*********`) to log in as Louise Cunningham, CUNY ID 20663572.

## Algorithms
- **Insertion sort** – O(n²): slides each account left into place. Only run up to 10,000 accounts.
- **Quicksort** – O(n log n) average: splits around a pivot (last element) and sorts each side.
- **Radix sort** – O(d·n): sorts balances in cents one digit at a time using 10 buckets (d = 7).
- **Linear search** – O(n): checks every account one by one.
- **Binary search** – O(log n): halves a copy of the list sorted by CUNY ID each step.
- **Hash table** – O(1) average: `unordered_map` jumps straight to the account by CUNY ID.

## Data
`generate_customers.py` builds 1,000,000 fake customers using names, cities and balance ranges from the free 1,000-row sample of the Kaggle "Bank Customers Synthetic Dataset." The fixed seed (377) makes the data the same every run.

## Report
[Project Report (PDF)](docs/JJAYBank_Report.pdf)
