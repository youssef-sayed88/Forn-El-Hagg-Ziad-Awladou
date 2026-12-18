#ifndef BREAD_OVEN_SIMULATOR_SJF_H
#define BREAD_OVEN_SIMULATOR_SJF_H

#include "Order.h"
#include "SchedulingTypes.h"
#include <bits/stdc++.h>

using namespace std;

class SJF {
public:
    static SimulationResult run(const vector<Order>& orders);
};

#endif
