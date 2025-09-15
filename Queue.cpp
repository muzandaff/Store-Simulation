#include "Queue.h"
#include <iostream>

using namespace std;

// custructor for queue
Queue::Queue() {
  // initalize the head and tail to null
  front = nullptr;
  rear = nullptr;
}

// function to add an element to queue
void Queue::enQueue(queueNodeData data) {
  // create a new node
  queueNode *newNode = new queueNode;
  // assign data to the new node
  newNode->data = data;
  // set next pointer to null
  newNode->nextPtr = nullptr;

  // if queue is empty, make the new node both front and rear
  if (!front) {
    front = newNode;
    rear = newNode;
    return;
  }

  // otherwise, add the new node to the end of the queue
  rear->nextPtr = newNode;
  rear = newNode;
}

// function to delete an element from queue
queueNodeData Queue::deQueue() {
  // if queue is empty
  if (!front) {
    // print error message
    cerr << "Error: Queue is empty." << endl;

    // return queueNodeData
    return queueNodeData();
  }

  // store the address of the node to be deleted
  queueNode *toDelete = front;
  // moce front pointer to the next node
  front = front->nextPtr;

  // ger the data from the node to be deleted
  queueNodeData data = toDelete->data;

  // delete the node
  delete toDelete;

  // if the queue is now empty, set rear pointer to null
  if (front == nullptr)
    rear = nullptr;

  return data;
}

// function to peek at the front element of the queue
queueNodeData Queue::peek() { return front->data; }

// function to check if the queue is empty
bool Queue::queueEmpty() {
  // return true if front pointer is null
  return front == nullptr;
}

// function to print the queue
void Queue::printQueue() {
  // placeholder
  cout << "\n";
}
