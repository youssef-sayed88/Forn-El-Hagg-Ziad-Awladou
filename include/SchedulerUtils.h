#ifndef BREAD_OVEN_SIMULATOR_SCHEDULER_UTILS_H
#define BREAD_OVEN_SIMULATOR_SCHEDULER_UTILS_H

#include "SchedulingTypes.h"
#include <bits/stdc++.h>

using namespace std;

namespace SchedulerUtils {
    void addSegment(vector<GanttSegment>& chart,
                    long long startTime,
                    long long endTime,
                    int orderId);

    SimulationResult buildResult(const vector<Order>& orders,
                                 const vector<long long>& firstStartTimes,
                                 const vector<long long>& completionTimes,
                                 vector<GanttSegment> ganttChart);
}

#endif
