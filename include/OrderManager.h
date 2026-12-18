#ifndef BREAD_OVEN_SIMULATOR_ORDER_MANAGER_H
#define BREAD_OVEN_SIMULATOR_ORDER_MANAGER_H

#include "Order.h"
#include <bits/stdc++.h>

using namespace std;

class OrderManager {
public:
    OrderManager();

    bool addOrder(const Order& order);
    bool removeOrder(int orderId);

    // Read-only access: schedulers can inspect orders but cannot modify the manager's data.
    const vector<Order>& getOrders() const noexcept;

private:
    vector<Order> orders;
};

#endif
