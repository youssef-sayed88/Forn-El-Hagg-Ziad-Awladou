#ifndef BREAD_OVEN_SIMULATOR_SRTF_H
#define BREAD_OVEN_SIMULATOR_SRTF_H

#include "Order.h"
#include "SchedulingTypes.h"
#include <bits/stdc++.h>

using namespace std;

class SRTF {
public:
    static SimulationResult run(const vector<Order>& orders);
};

#endif
