//============================================================================
// Name        : HashTable.cpp
// Author      : Kester NKese
// Version     : 1.0
// Copyright   : Copyright © 2023 SNHU COCE
// Description : Lab 4-2 Hash Table
//============================================================================

#include <iostream>
#include <vector>
#include <climits>
#include <cstdlib>

#include "HashTable.hpp"

using namespace std;

//============================================================================
// Constructors & Destructor
//============================================================================
HashTable::HashTable() {
    tableSize = DEFAULT_SIZE;
    nodes.resize(tableSize);
}

HashTable::HashTable(unsigned int size) {
    tableSize = size;
    nodes.resize(tableSize);
}

HashTable::~HashTable() {
    for (unsigned int i = 0; i < tableSize; i++) {
        Node* current = nodes[i].next;
        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }
}

//============================================================================
// Hash function
//============================================================================
unsigned int HashTable::hash(unsigned int key) const {
    return key % tableSize;
}

//============================================================================
// Insert a bid (with chaining)
//============================================================================
void HashTable::Insert(Bid bid) {
    unsigned int key = 0;
    try {
        key = hash(stoul(bid.bidId));
    }
    catch (...) {
        key = 0;
    }

    // Empty bucket → place directly
    if (nodes[key].key == UINT_MAX) {
        nodes[key].key = key;
        nodes[key].bid = bid;
        nodes[key].next = nullptr;
        return;
    }

    // Collision → append to chain
    Node* current = &nodes[key];
    while (current->next != nullptr)
        current = current->next;

    current->next = new Node(bid, key);
}

//============================================================================
// Print all bids
//============================================================================
void HashTable::PrintAll() const {
    for (unsigned int i = 0; i < tableSize; i++) {
        if (nodes[i].key != UINT_MAX) {
            const Node* current = &nodes[i];
            while (current != nullptr) {
                cout << "Key " << current->key << ": "
                    << current->bid.bidId << " | "
                    << current->bid.title << " | "
                    << current->bid.amount << " | "
                    << current->bid.fund << endl;
                current = current->next;
            }
        }
    }
}

//============================================================================
// Remove a bid by ID
//============================================================================
void HashTable::Remove(const string& bidId) {
    unsigned int key = 0;
    try {
        key = hash(stoul(bidId));
    }
    catch (...) {
        key = 0;
    }

    Node* bucket = &nodes[key];

    if (bucket->key == UINT_MAX)
        return; // empty bucket

    // Case 1: removing head
    if (bucket->bid.bidId == bidId) {

        if (bucket->next != nullptr) {
            Node* nextNode = bucket->next;

            bucket->bid = nextNode->bid;
            bucket->key = nextNode->key;
            bucket->next = nextNode->next;

            delete nextNode;
        }
        else {
            bucket->key = UINT_MAX;
            bucket->bid = Bid();
            bucket->next = nullptr;
        }
        return;
    }

    // Case 2: remove from chain
    Node* prev = bucket;
    Node* current = bucket->next;

    while (current != nullptr) {
        if (current->bid.bidId == bidId) {
            prev->next = current->next;
            delete current;
            return;
        }
        prev = current;
        current = current->next;
    }
}

//============================================================================
// Search for a bid
//============================================================================
Bid HashTable::Search(const string& bidId) const {
    unsigned int key = 0;
    try {
        key = hash(stoul(bidId));
    }
    catch (...) {
        key = 0;
    }

    const Node* current = &nodes[key];

    while (current != nullptr) {
        if (current->key != UINT_MAX &&
            current->bid.bidId == bidId) {
            return current->bid;
        }
        current = current->next;
    }

    return Bid(); // not found
}

//============================================================================
// Count total bids
//============================================================================
size_t HashTable::Size() const {
    size_t count = 0;

    for (unsigned int i = 0; i < tableSize; i++) {
        const Node* current = &nodes[i];

        if (current->key == UINT_MAX)
            continue;

        while (current != nullptr) {
            count++;
            current = current->next;
        }
    }

    return count;
}
