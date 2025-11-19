# CS300 Hash Table Project  
Implementation of a hash table in C++ for storing, retrieving, and managing bid data.

## 📌 Overview  
This project was developed for the CS300 course to demonstrate understanding and implementation of fundamental data structures — specifically **hash tables**.  
The program loads bid records from a CSV file, stores them in a hash table using chaining, and provides an interactive menu to search, insert, remove, and display bids.


<img width="1455" height="774" alt="bid" src="https://github.com/user-attachments/assets/3ce80afe-c74a-4762-8266-eee8b3ae7ca0" />

The project includes:
- Custom hash function  
- Separate chaining using linked lists  
- CSV parsing utility  
- Dynamic insertion, lookup, and removal  
- Console-based user interface  

## 🚀 Features  
- **Load bids** from a CSV dataset  
- **Hash table insertion** using `key % tableSize`  
- **Efficient O(1) average lookup**  
- **Search for bids by Bid ID**  
- **Remove bids** from the hash table  
- **Display all loaded bids** in table form  

# CS300 Hash Table Project

## 🗂️ File Structure

├── main.cpp
├── HashTable.hpp
├── CSVparser.hpp
├── CSVparser.cpp
├── eBid_Monthly_Sales.csv
├── eBid_Monthly_Sales_Dec_2016.csv
├── *.vcxproj # Visual Studio project files
├── x64/Debug # Build artifacts (optional to ignore)
└── README.md


## 🛠️ Build Instructions

### Windows (Visual Studio)
1. Open the `.vcxproj` file in Visual Studio  
2. Select **Build > Build Solution**  
3. Run using **Ctrl + F5**

### g++ (Linux / WSL / Mac)
Compile:

==============================
    CS300 Hash Table Menu
==============================
1. Load Bids
2. Display All Bids
3. Find Bid
4. Remove Bid
9. Exit
Enter choice:


Enter Bid ID to search: 96241
Bid ID: 96241
Title: 5 Laptops
Fund: General Fund
Amount: $36.99



```bash
g++ -std=c++17 main.cpp CSVparser.cpp -o HashTable
./HashTable
