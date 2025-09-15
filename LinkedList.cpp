#include "LinkedList.h"
#include <iostream>

using namespace std;

//initalize the static memeber variable
int LinkedList::listCount = 0;

//constructor for linked list
LinkedList::LinkedList()
{
  //initalize the head to null
  headPtr = nullptr;
}

//function to add an element to linked list 
void LinkedList::addElement(listType data)
{
  //create a new node
  Node*newNode = new Node;
  //assign data to the new node 
  newNode->data = data;
  //set next pointer to nullptr
  newNode->nextPtr = nullptr;

  // if list is empty or the new element has a smaller enterQTime, insert at the front
  if (!headPtr || headPtr->data.enterQTime > data.enterQTime) {
    newNode->nextPtr = headPtr;
    headPtr = newNode;
    return;
  }

  //initialze current node to head
  Node* currentPtr = headPtr;

  //traverse the list to find the correct position to insert the new node
  while (currentPtr->nextPtr && currentPtr->nextPtr->data.enterQTime < data.enterQTime)
    {
      //move to the next node
      currentPtr = currentPtr->nextPtr;
    }
  
    //insert the new node into list
    newNode->nextPtr = currentPtr->nextPtr;
    currentPtr->nextPtr = newNode;
    // increment the list count
    listCount++;
}
//function to return the data of the first element in the list 
listType LinkedList::peek()
{
  //return the data of the head node
  return headPtr->data;
}

//function to delete the first element from list
void LinkedList::delElement()
{
  if (headPtr) {
    //store the address of the node
    Node*toDelete = headPtr;
    //update head pointer to the next node
    headPtr = headPtr->nextPtr;
    //delete the node
    delete toDelete;
    //decrement the list count
    listCount--;
  }
}

//function to print the elements of the list
void LinkedList::printList()
{
    //placeholder
    cout << "\n";
}

//function to check if the list is empty
bool LinkedList::listIsEmpty()
{
  //if the head pointer is null, the list is empty
  return headPtr == nullptr;
} 