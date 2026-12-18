#include "OrderManager.h"
#include <bits/stdc++.h>

using namespace std;

OrderManager::OrderManager()
    : orders{
          {1, 0, 7, 2},
          {2, 1, 4, 1},
          {3, 2, 9, 3},
          {4, 3, 5, 2},
          {5, 5, 2, 4}
      } {}

bool OrderManager::addOrder(const Order& order) {
    if (order.id <= 0 || order.arrivalTime < 0 || order.burstTime <= 0) {
        return false;
    }

    const auto duplicate = find_if(
        orders.begin(), orders.end(),
        [&order](const Order& current) { return current.id == order.id; }
    );

    if (duplicate != orders.end()) {
        return false;
    }

    orders.push_back(order);
    return true;
}

bool OrderManager::removeOrder(int orderId) {
    if (orders.size() <= 5) {
        return false;
    }

    const auto order = find_if(
        orders.begin(), orders.end(),
        [orderId](const Order& current) { return current.id == orderId; }
    );

    if (order == orders.end()) {
        return false;
    }

    orders.erase(order);
    return true;
}

const vector<Order>& OrderManager::getOrders() const noexcept {
    return orders;
}
