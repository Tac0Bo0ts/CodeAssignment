#ifndef NODE_H
#define NODE_H

using namespace std;
#include <string>

class Node {
private:
    int id;  // Added for member ID
    string name;
    string joinDate;
    Node* next;  // For potential linked list chaining (unused in vector impl)

public:
    Node(int id = -1, const string& name = "", const string& joinDate = "");  // Updated constructor

    int getID() const;  // Added getter
    string getName() const;
    string getJoinDate() const;
    Node* getNext() const;

    void setID(int newID);  // Added setter
    void setName(const string& newName);
    void setJoinDate(const string& newDate);
    void setNext(Node* nextNode);
};

#endif