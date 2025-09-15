#pragma once 

#include "LinkedList.h"
#include "Queue.h"
#include <vector> 

using namespace std;

struct queueData {
  int queueCount = 0; // current queue length 
  int totalIdleTime = 0; // if queueCount = 0 this is incremented 
  int totalOverTime = 0; // incremented if current time > 720 & there are people in line 
  int maxQueueLength = 0; // if current queueCount > maxQueueLength then reset 
  int currItems = 0; // update as customers are added/removed from queue
  int totalItems = 0; // running count of items purchased
  vector<int> cartList; // running list of carts helped
};

int ItemsGenerator();
//PRE: The rand() function is seeded to generate random numbers
//POST: The function returns an integer representing the random number of items a customer will buy
// The returned integer is within the range specified for each customer segment:
// 40% of customers buy between 1 and 10 items 
// 30% of customers buy between 11 and 20 items 
// 20% of customers buy between 21 and 30 items 
// 10% of customers buy between 31 and 60 items 

int CheckoutCount();
//PRE: Gets the number of checkouts from the user
//POST: Returns an integer representing the number of checkout lines (1 to 10) based on the user input

void CheckoutDeparture(vector<Queue> &checkoutLines, vector<queueData> &data, int currentTime); 
//PRE: The checkoutLines vector represents the checkout lines, data vector stores information about each line's status, and currentTime is an integer indicating the current time 
//POST: Updates the state of checkout lines and customer data based on customer departures triggered by their availability and the current time
// Customers are dequeued from non-empty lines if they are available for checkout, and corresponding data (queueCount, totalOverTime, currItems, totalItems) are updated to reflect these departures and any overtime occurrences past 12:00 

void printData(vector<queueData> &data);
//PRE: None 
//POST: Prints the data from the simulation 

bool CustomersLeft(vector<Queue> &checkoutLines, LinkedList &customersInStore);
//PRE: The checkoutLines vector represents the checkout lines, and customersInStore represents the customers in the store
//POST: Checks if any customers are remaining in the store 
// Returns true if there are still customers present 
// Returns false if the store and all checkout lines are empty, which means no customers are left 