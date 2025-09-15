#pragma once 

struct queueNodeData {
  int timeAvailable; // time of clock when the customer is dequeued
  int itemCount; // number of items for current customer
};

struct queueNode {
  queueNodeData data;
  queueNode *nextPtr;
};

class Queue {
private:
  queueNode *front;
  queueNode *rear;

public:
  Queue();
  void enQueue(queueNodeData); // add the item to the end of the queue
  queueNodeData
  deQueue(); // remove an item from the front of the queue
  queueNodeData
  peek(); // return the data from the front of the queue
  bool queueEmpty(); // check if the queue is empty
  void printQueue(); // print the queue
};