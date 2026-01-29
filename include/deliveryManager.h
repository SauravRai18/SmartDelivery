#ifndef DELIVERYMANAGER_H
#define DELIVERYMANAGER_H

#include <iostream>
#include <thread>
#include <chrono>
#include <queue>
#include <mutex>
#include <vector>
#include <cstdlib>   // for rand
#include "order.h"
#include "deliveryPartner.h"

using namespace std;
using namespace std::chrono;

class DeliveryManager {
private:
    mutex mtx; // protect shared queue
public:
    void processOrder(Order &order, DeliveryPartner &partner) {
        lock_guard<mutex> lock(mtx); // make console output thread-safe

        cout << "📦 Order " << order.orderId
             << " assigned to Partner " << partner.id << endl;

        partner.available = false;
        order.status = ASSIGNED;
        int delay = rand() % 3 + 1;
        this_thread::sleep_for(seconds(delay));

        order.status = PICKED;
        cout << "🍽️ Order " << order.orderId << " picked from restaurant by Partner " << partner.id << endl;

        delay = rand() % 3 + 1;
        this_thread::sleep_for(seconds(delay));

        order.status = DELIVERED;
        cout << "✅ Order " << order.orderId << " delivered by Partner " << partner.id << endl;

        partner.available = true;
    }

    void assignOrders(queue<Order*> &orders, vector<DeliveryPartner*> &partners) {
        vector<thread> threads;

        while (!orders.empty()) {
            for (auto &partner : partners) {
                if (orders.empty()) break;

                if (partner->available) {
                    Order *order = orders.front();
                    orders.pop();

                    threads.push_back(thread(&DeliveryManager::processOrder, this, ref(*order), ref(*partner)));
                }
            }
            this_thread::sleep_for(milliseconds(100)); // small wait before next check
        }

        // Wait for all threads to finish
        for (auto &t : threads) {
            if (t.joinable()) t.join();
        }
    }
};

#endif
