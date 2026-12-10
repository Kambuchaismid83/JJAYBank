# JJAY Bank – CSCI 377 Team Project

Team: Anthony Remolina & Cheickna Konte
Course: CSCI 377 Computer Algorithms, John Jay College (Fall 2026)

## About
A terminal banking program that loads 1,000,000 customer accounts from a CSV and compares sorting and searching algorithms on real timing data.

## Features
- Sort by balance: Insertion sort O(n²), Quicksort O(n log n) avg, Radix sort O(d·n)
- Search by CUNY ID: Linear O(n), Binary O(log n), Hash table O(1)
- SSN login (hidden with stars), check balance, deposit, withdraw, transfer
- Create and delete accounts

## How to run
1. Unzip `customers.zip` so `customers.csv` is in the same folder as `JJAYBank.cpp`
   (or run `python generate_customers.py` to make it).
2. Open the project in Visual Studio, set **Release** and **x64**.
3. Press **Ctrl + F5**.

## Data
`generate_customers.py` builds 1,000,000 fake customers using names, cities and balance ranges from the free 1,000 row sample of the Kaggle "Bank Customers Synthetic Dataset." Fixed seed (377) so the data is the same every run.
