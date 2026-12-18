#ifndef BREAD_OVEN_SIMULATOR_PRIORITY_H
#define BREAD_OVEN_SIMULATOR_PRIORITY_H

#include "Order.h"
#include "SchedulingTypes.h"
#include <bits/stdc++.h>

using namespace std;

class Priority {
public:
    static SimulationResult run(const vector<Order>& orders);
};

#endif
