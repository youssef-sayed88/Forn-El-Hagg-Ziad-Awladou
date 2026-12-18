#ifndef BREAD_OVEN_SIMULATOR_ROUND_ROBIN_H
#define BREAD_OVEN_SIMULATOR_ROUND_ROBIN_H

#include "Order.h"
#include "SchedulingTypes.h"
#include <bits/stdc++.h>

using namespace std;

class RoundRobin {
public:
    static SimulationResult run(const vector<Order>& orders, long long quantum);
};

#endif
