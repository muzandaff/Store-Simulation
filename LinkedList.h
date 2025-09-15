#pragma once 

struct listType {
  int cartId; // unique id assigned for each cart
  int itemCount; // amount of items the customer will get (randomly generated)
  int enterQTime; // current time + shopping time
  int exitQTime; // enterQtime + checkout time
};

struct Node {
  listType data; // data stored in the node
  Node *nextPtr; // pointer to the next node
};

class LinkedList {
private: 
  Node *headPtr; // pointer to the first node

public:
  LinkedList(); // constructor
  void addElement(listType); // add cart info to the list
  listType peek(); // gets the data from the front of the list
  void delElement(); // deletes the front element
  void printList();
  bool listIsEmpty(); // checks if the list is empty
  static int listCount; // keeps track of the number of elements in the list
};