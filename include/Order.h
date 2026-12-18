#ifndef BREAD_OVEN_SIMULATOR_ORDER_H
#define BREAD_OVEN_SIMULATOR_ORDER_H

#include <bits/stdc++.h>

using namespace std;

struct Order {
    int id{};
    long long arrivalTime{};
    long long burstTime{};
    int priority{};
};

#endif
