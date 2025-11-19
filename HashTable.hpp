#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include <string>
#include <vector>
#include <climits>

const unsigned int DEFAULT_SIZE = 12031;   

struct Bid {
    std::string bidId;
    std::string title;
    std::string fund;
    double amount;

    Bid() : amount(0.0) {}
};

class HashTable {
private:
    struct Node {
        Bid bid;
        unsigned int key;
        Node* next;

        Node() : key(UINT_MAX), next(nullptr) {}
        Node(Bid aBid) : Node() { bid = aBid; }
        Node(Bid aBid, unsigned int aKey) : Node(aBid) { key = aKey; }
    };

    std::vector<Node> nodes;
    unsigned int tableSize;

    unsigned int hash(unsigned int key) const;

public:
    HashTable();
    HashTable(unsigned int size);
    virtual ~HashTable();

    void Insert(Bid bid);
    void PrintAll() const;
    void Remove(const std::string& bidId);
    Bid Search(const std::string& bidId) const;
    size_t Size() const;
};

#endif // HASH_TABLE_HPP
