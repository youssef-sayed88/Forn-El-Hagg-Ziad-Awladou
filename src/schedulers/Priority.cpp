#include "schedulers/Priority.h"
#include "SchedulerUtils.h"
#include <bits/stdc++.h>

using namespace std;

SimulationResult Priority::run(const vector<Order>& orders) {
    const size_t n = orders.size();
    vector<bool> completed(n, false);
    vector<long long> firstStartTimes(n, -1);
    vector<long long> completionTimes(n, 0);
    vector<GanttSegment> ganttChart;

    long long currentTime = 0;
    size_t completedCount = 0;

    while (completedCount < n) {
        int selected = -1;

        for (size_t i = 0; i < n; ++i) {
            if (completed[i] || orders[i].arrivalTime > currentTime) {
                continue;
            }

            if (selected == -1 ||
                orders[i].priority < orders[static_cast<size_t>(selected)].priority ||
                (orders[i].priority == orders[static_cast<size_t>(selected)].priority &&
                 orders[i].arrivalTime < orders[static_cast<size_t>(selected)].arrivalTime) ||
                (orders[i].priority == orders[static_cast<size_t>(selected)].priority &&
                 orders[i].arrivalTime == orders[static_cast<size_t>(selected)].arrivalTime &&
                 i < static_cast<size_t>(selected))) {
                selected = static_cast<int>(i);
            }
        }

        if (selected == -1) {
            long long nextArrival = numeric_limits<long long>::max();
            for (size_t i = 0; i < n; ++i) {
                if (!completed[i]) {
                    nextArrival = min(nextArrival, orders[i].arrivalTime);
                }
            }

            SchedulerUtils::addSegment(ganttChart, currentTime, nextArrival, -1);
            currentTime = nextArrival;
            continue;
        }

        const size_t index = static_cast<size_t>(selected);
        firstStartTimes[index] = currentTime;
        currentTime += orders[index].burstTime;
        completionTimes[index] = currentTime;
        completed[index] = true;
        ++completedCount;

        SchedulerUtils::addSegment(ganttChart,
                                   firstStartTimes[index],
                                   completionTimes[index],
                                   orders[index].id);
    }

    return SchedulerUtils::buildResult(
        orders, firstStartTimes, completionTimes, move(ganttChart)
    );
}
