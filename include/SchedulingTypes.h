#ifndef BREAD_OVEN_SIMULATOR_SCHEDULING_TYPES_H
#define BREAD_OVEN_SIMULATOR_SCHEDULING_TYPES_H

#include "Order.h"
#include <bits/stdc++.h>

using namespace std;

struct GanttSegment {
    long long startTime{};
    long long endTime{};
    int orderId{-1}; // -1 represents an idle oven.
};

struct OrderStatistics {
    int orderId{};
    long long arrivalTime{};
    long long burstTime{};
    int priority{};
    long long startTime{-1};
    long long completionTime{};
    long long waitingTime{};
    long long turnaroundTime{};
    long long responseTime{};
};

struct SimulationResult {
    vector<GanttSegment> ganttChart;
    vector<OrderStatistics> statistics;
    double averageWaitingTime{};
    double averageTurnaroundTime{};
    double averageResponseTime{};
};

#endif
