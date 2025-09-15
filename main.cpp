// Names: Mahnoor Shahid, Muzan Daffaallah
// Date: 04/18/2024
// Assignment: Simulation PRGM 14
// Source: ChatGPT & Google Gemini for debugging & help with some parts of logic
// Extra: Analysis of our simulation and our plan of how we created this code
// are in the .txt files!!!

/* Our simulation program starts by setting up things like how long the
simulation will run, what the current time is, keeping track of carts, and
organizing data for customers and checkout lines. Then, it runs the simulation
to see how the store works until either everyone leaves or the time limit is up.
In each step, the program creates new customers if there's time, handles people
leaving checkout lines, deals with new customers arriving, keeps track of stats
for each checkout line, and moves time forward. Once it's done, it shows the
stats for each checkout line.
*/

#include "Functions.h"
#include "LinkedList.h"
#include "Queue.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
  // max simulation time
  const int max_time = 720;

  // random number generator
  srand(time(0));

  // initilize current time
  int currentTime = 0;

  // initilize cartId
  int cartId = 1;
  // get number of checkout lines
  int checkoutLinesCount = CheckoutCount();

  // creating the data structures
  LinkedList customersInStore;
  vector<Queue> checkOutLines(checkoutLinesCount);
  vector<queueData> checkOutData(checkoutLinesCount);

  // simulating the store to 720
  while (CustomersLeft(checkOutLines, customersInStore) || currentTime == 0) {

    if (currentTime < max_time) {
      // creating random number of customers (it is between 1 to 3 customers)
      int customersArrived = (rand() % 2) + 1;
      // loop to create customers
      for (int i = 0; i < customersArrived; i++) {
        // create number customer object
        listType customer;
        // assign a unique cart ID to the customer
        customer.cartId = cartId++;
        // generator random number of items
        customer.itemCount = ItemsGenerator();

        // generate a random shopping time for each item
        int oneItemTime = (rand() % 31) + 30;

        // calculate the total shopping time for the customer
        int shoppingTime = customer.itemCount * oneItemTime;
        // convert shopping time to mins and round up to the nearest min
        shoppingTime = ceil(shoppingTime / 60);
        // calculate time when the customer enters the queue
        customer.enterQTime = currentTime + shoppingTime;

        // calculate time when the customer exits queue
        customer.exitQTime =
            customer.enterQTime + (ceil(customer.itemCount / 4.0));

        // add the customer to the list of customers in the store
        customersInStore.addElement(customer);
      }
    }

    // updating the checkout lines
    CheckoutDeparture(checkOutLines, checkOutData, currentTime);

    while (customersInStore.listIsEmpty() == false &&
           customersInStore.peek().enterQTime == currentTime) {
      // adding the customer to the shortest queue
      int shortestQueue = 0;
      // finding the shortest queue (smallest number of customers)
      for (int i = 1; i < checkoutLinesCount; i++) {
        if (checkOutData[i].queueCount <
            checkOutData[shortestQueue].queueCount) {
          shortestQueue = i;
        }
      }

      // create data object
      queueNodeData data;
      // copy item count
      data.itemCount = customersInStore.peek().itemCount;
      // calculate the time when customer will be available at checkout
      data.timeAvailable = currentTime +
                           (ceil(customersInStore.peek().itemCount / 4.0)) +
                           (checkOutData[shortestQueue].currItems / 4.0);

      // add the customer to the shortest checkout line
      checkOutLines[shortestQueue].enQueue(data);

      // update checkout lines stats
      checkOutData[shortestQueue].queueCount++;
      checkOutData[shortestQueue].currItems +=
          customersInStore.peek().itemCount;
      checkOutData[shortestQueue].cartList.push_back(
          customersInStore.peek().cartId);

      // remove customer from store
      customersInStore.delElement();
    }

    // updating the data in queue
    for (int i = 0; i < checkoutLinesCount; i++) {
      // checking if the current queue count is greater than the maximum queue
      // length
      if (checkOutData[i].queueCount > checkOutData[i].maxQueueLength) {
        // if it is then update the maximum queue length
        checkOutData[i].maxQueueLength = checkOutData[i].queueCount;
      }
      // checking if the checkout line is idle
      if (checkOutData[i].currItems == 0) {
        // increment the total idle time for this checkout line
        checkOutData[i].totalIdleTime++;
      }
      // checking if there are items being processed and if the current time is
      // past 12:00 PM
      if (checkOutData[i].currItems > 0 && currentTime > 720) {
        // incremement total overtime for this checkout line
        checkOutData[i].totalOverTime++;
      }
    }
    // increment the current time
    currentTime++;
  }
  // print the data of the checkout lines
  printData(checkOutData);

  return 0;
}