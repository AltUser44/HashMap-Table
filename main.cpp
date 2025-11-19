#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include "CSVparser.hpp"
#include "HashTable.hpp"

using namespace std;

// ===== Helper Function =====
double strToDouble(string str, char ch) {
    str.erase(remove(str.begin(), str.end(), ch), str.end());
    return atof(str.c_str());
}

// ===== Load CSV =====
vector<Bid> loadBids(string csvPath) {
    cout << "Loading CSV file: " << csvPath << endl;

    vector<Bid> bids;
    csv::Parser file(csvPath);

    cout << "Rows: " << file.rowCount() << endl;

    for (unsigned int i = 0; i < file.rowCount(); i++) {
        Bid bid;

        bid.bidId = file[i]["Auction ID"];
        bid.title = file[i]["Auction Title "];       // includes trailing space
        bid.fund = file[i]["Fund"];
        bid.amount = strToDouble(file[i]["Winning Bid "], '$'); // includes trailing space

        bids.push_back(bid);
    }

    return bids;
}

// ===== Main =====
int main() {
    HashTable bidTable;
    vector<Bid> bids;

    int choice = 0;
    string searchBidId;

    while (choice != 9) {
        cout << "==============================" << endl;
        cout << "    CS300 Hash Table Menu     " << endl;
        cout << "==============================" << endl;
        cout << "1. Load Bids" << endl;
        cout << "2. Display All Bids" << endl;
        cout << "3. Find Bid" << endl;
        cout << "4. Remove Bid" << endl;
        cout << "9. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string filename = "eBid_Monthly_Sales.csv";
            clock_t start = clock();

            bids = loadBids(filename);
            for (auto& bid : bids)
                bidTable.Insert(bid);

            clock_t end = clock();
            double elapsed = (double)(end - start) / CLOCKS_PER_SEC;

            cout << bids.size() << " bids loaded." << endl;
            cout << "Time: " << elapsed << " seconds\n" << endl;
            break;
        }

        case 2:
            bidTable.PrintAll();
            break;

        case 3:
            cout << "Enter Bid ID to search: ";
            cin >> searchBidId;
            {
                Bid found = bidTable.Search(searchBidId);
                if (!found.bidId.empty())
                    cout << "Found: " << found.bidId << " | " << found.title
                    << " | " << found.amount << " | " << found.fund << endl;
                else
                    cout << "Bid not found." << endl;
            }
            break;

        case 4:
            cout << "Enter Bid ID to remove: ";
            cin >> searchBidId;
            bidTable.Remove(searchBidId);
            cout << "Bid removed (if it existed)." << endl;
            break;

        case 9:
            cout << "Exiting..." << endl;
            break;

        default:
            cout << "Invalid choice." << endl;
            break;
        }
    }

    return 0;
}
