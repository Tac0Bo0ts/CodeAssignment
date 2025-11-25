#pragma once
#include "Node.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <algorithm>  // For find_if

using std::string;
using std::vector;
using namespace std;

class HashTable {  // Removed template for simplicity (T=Node); adjust if needed
private:
    vector<Node>* table;
    int tableSize;
    int table_items;  // Made class member

public:
    HashTable(int size = 20) {
        table_items = 0;
        tableSize = size;
        table = new vector<Node>[tableSize];
    }

    ~HashTable() {  // Added destructor
        delete[] table;
    }

    int hashFunction(int key) {
        return key % tableSize;
    }

    void insertMember(int id, string name, string joinDate) {
        // Check for duplicate
        if (searchMember(id).getID() != -1) {
            cout << "Can't add duplicate members." << endl;
            return;
        }
        int item_hash = hashFunction(id);
        table[item_hash].push_back(Node(id, name, joinDate));
        table_items++;
    }

    Node searchMember(int id) {
        int item_hash = hashFunction(id);
        for (const auto& node : table[item_hash]) {
            if (node.getID() == id) {
                return node;
            }
        }
        return Node(-1, "", "");  // Invalid "null" Node
    }

    bool updateMember(int id, string newName, string newJoinDate) {
        int item_hash = hashFunction(id);
        for (auto& node : table[item_hash]) {
            if (node.getID() == id) {
                node.setName(newName);
                node.setJoinDate(newJoinDate);
                return true;
            }
        }
        return false;
    }

    bool deleteMember(int id) {
        int item_hash = hashFunction(id);
        auto it = std::remove_if(table[item_hash].begin(), table[item_hash].end(),
                                 [id](const Node& node) { return node.getID() == id; });
        if (it != table[item_hash].end()) {
            table[item_hash].erase(it, table[item_hash].end());
            table_items--;
            return true;
        }
        return false;
    }

    void saveCSV(string fileName) {
        ofstream clubdata(fileName);
        if (!clubdata.is_open()) {
            cout << "Error opening file for save." << endl;
            return;
        }
        clubdata << "Bucket, ID, Name, Join Date\n";
        for (int i = 0; i < tableSize; ++i) {
            for (const auto& node : table[i]) {
                clubdata << i << ", " << node.getID() << ", " << node.getName() << ", " << node.getJoinDate() << endl;
            }
        }
        clubdata.close();
        cout << "Saved to " << fileName << endl;
    }

    void loadCSV(string fileName) {
        ifstream clubdata(fileName);
        if (!clubdata.is_open()) {
            cout << "Error: Could not open file: " << fileName << endl;
            return;
        }
        string line;
        bool first = true;
        while (getline(clubdata, line)) {
            if (first) { first = false; continue; }  // Skip header
            // Simple parse: assume CSV format "bucket, id, name, date"
            // In production, use stringstream for robust parsing
            size_t comma1 = line.find(',');
            size_t comma2 = line.find(',', comma1 + 1);
            size_t comma3 = line.find(',', comma2 + 1);
            if (comma1 != string::npos && comma2 != string::npos && comma3 != string::npos) {
                int bucket = stoi(line.substr(0, comma1));
                int id = stoi(line.substr(comma1 + 1, comma2 - comma1 - 1));
                string name = line.substr(comma2 + 1, comma3 - comma2 - 1);
                string date = line.substr(comma3 + 1);
                // Clear bucket and re-insert (simple; assumes no dups)
                table[bucket].clear();
                insertMember(id, name, date);
            }
        }
        clubdata.close();
        cout << "Loaded from " << fileName << endl;
    }

    void displayInfo() {
        if (table_items == 0) {
            cout << "There are no members in this club." << endl;
            return;
        }
        cout << "Members:\n";
        for (int i = 0; i < tableSize; ++i) {
            if (!table[i].empty()) {
                cout << "Bucket " << i << ":" << endl;
                for (const auto& node : table[i]) {
                    cout << "  ID: " << node.getID() << " | Name: " << node.getName() << " | Join Date: " << node.getJoinDate() << endl;
                }
            }
        }
    }
};