#ifndef BREAD_OVEN_SIMULATOR_FCFS_H
#define BREAD_OVEN_SIMULATOR_FCFS_H

#include "Order.h"
#include "SchedulingTypes.h"
#include <bits/stdc++.h>

using namespace std;

class FCFS {
public:
    static SimulationResult run(const vector<Order>& orders);
};

#endif
