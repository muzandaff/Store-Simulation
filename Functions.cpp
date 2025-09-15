#include "LinkedList.h"
#include "Queue.h"
#include "Functions.h"
#include <iostream>
#include <iomanip>
#include <random>
#include <vector>

using namespace std;

//function tpo generate the random amount of items a customer will buy
int ItemsGenerator() {
  //generating random number between 1 and 100
  int randNum = rand() % 101;

  // 40% of the customers get 10 or less items
  if (randNum <= 40) {
    return (rand()% 10) + 1;
  }

  // 30% of the customers get 11-20 items
  else if (randNum <= 70) {
    return (rand()% 10) + 11;
  }

  // 20% of the customers get 21-30 items
  else if (randNum <= 90) {
    return (rand()% 10) + 21;
  }

  // 10% of the customers get 31-60 items
  else {
    return (rand()% 30) + 31;
  }
}

//function to generate the number of checkout lines
int CheckoutCount() {
  //get uder input for checkout lines amount
  int count;
  cout << "Enter the number of checkout lines (1-10): ";
  cin >> count;

  //if the user input is not between 1 and 10, keep asking until it is
  while (count < 1 || count > 10) {
    cout << "Number of checkout lines must be between 1 and 10\n";
    cout << "\nEnter number of checkout lines: ";
    cin >> count;
  }

  //return the number of lines
  return count;
}

// function to handle the departure of customers from lines 
void CheckoutDeparture(vector<Queue> &checkoutLines, vector<queueData> &data,
                    int currentTime) {
  // loop through each line
  for (int i = 0; i < checkoutLines.size(); i++) {
    // if the line is not empty and the customer's time has come
    if (checkoutLines[i].queueEmpty() == false &&
        checkoutLines[i].peek().timeAvailable <= currentTime) {
      // dequeue the customer
      data[i].queueCount--;
      // if the time is past store hours 
      if (currentTime > 720)
        // increment over-time
        data[i].totalOverTime++;
      // subtract the number of items of the leaving customer from the current items count for this checkout line
      data[i].currItems -= checkoutLines[i].peek().itemCount;
      // add the number of items of the leaving customer to the total items count for this checkout line
      data[i].totalItems += checkoutLines[i].peek().itemCount;
      // dequeue the customer
      checkoutLines[i].deQueue();
    }
  }
}

// function to print the data of the checkout lines
void printData(vector<queueData> &data) {
  // loop through each checkout lines data
  for (int i = 0; i < data.size(); i++) {
    //print all data
    cout << "\nCHECKOUT LINE: " << i << endl;

    cout << "  " << setw(40) << left
         << "Total Customers Helped: " << data[i].cartList.size() << endl;
    cout << "  " << setw(40) << left
         << "Total Number of items: " << data[i].totalItems << endl;
    cout << "  " << setw(40) << left
         << "Max Line Length: " << data[i].maxQueueLength << endl;
    cout << "  " << setw(40) << left
         << "Total Idle Time: " << data[i].totalIdleTime << endl;
    cout << "  " << setw(40) << left
         << "Total Over Time: " << data[i].totalOverTime << endl;
  }
}

// function to see if there are any customers left in the store 
bool CustomersLeft(vector<Queue> &checkoutLines,
                         LinkedList &customersInStore) {
  //check if there are any customers in the store
  if (customersInStore.listIsEmpty() == false)
    return true;

  //if no customers are in the store, check each checkout line for customers
  for (int i = 0; i < checkoutLines.size(); i++) {
    if (checkoutLines[i].queueEmpty() == false)
      return true;
  }

  return false;
}