#include "Node.h"

using namespace std;

Node::Node(int id, const string& name, const string& joinDate)
    : id(id), name(name), joinDate(joinDate), next(nullptr) {}

int Node::getID() const {
    return id;
}

string Node::getName() const {
    return name;
}

string Node::getJoinDate() const {
    return joinDate;
}

Node* Node::getNext() const {
    return next;
}

void Node::setID(int newID) {
    id = newID;
}

void Node::setName(const string& newName) {
    name = newName;
}

void Node::setJoinDate(const string& newDate) {
    joinDate = newDate;
}

void Node::setNext(Node* nextNode) {
    next = nextNode;
}