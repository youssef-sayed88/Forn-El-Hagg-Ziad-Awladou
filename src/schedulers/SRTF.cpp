#include "schedulers/SRTF.h"
#include "SchedulerUtils.h"
#include <bits/stdc++.h>

using namespace std;

SimulationResult SRTF::run(const vector<Order>& orders) {
    const size_t n = orders.size();
    vector<long long> remainingTimes(n);
    vector<long long> firstStartTimes(n, -1);
    vector<long long> completionTimes(n, 0);
    vector<GanttSegment> ganttChart;

    for (size_t i = 0; i < n; ++i) {
        remainingTimes[i] = orders[i].burstTime;
    }

    long long currentTime = 0;
    size_t completedCount = 0;

    while (completedCount < n) {
        int selected = -1;

        for (size_t i = 0; i < n; ++i) {
            if (remainingTimes[i] <= 0 || orders[i].arrivalTime > currentTime) {
                continue;
            }

            if (selected == -1 ||
                remainingTimes[i] < remainingTimes[static_cast<size_t>(selected)] ||
                (remainingTimes[i] == remainingTimes[static_cast<size_t>(selected)] &&
                 orders[i].arrivalTime < orders[static_cast<size_t>(selected)].arrivalTime) ||
                (remainingTimes[i] == remainingTimes[static_cast<size_t>(selected)] &&
                 orders[i].arrivalTime == orders[static_cast<size_t>(selected)].arrivalTime &&
                 i < static_cast<size_t>(selected))) {
                selected = static_cast<int>(i);
            }
        }

        if (selected == -1) {
            long long nextArrival = numeric_limits<long long>::max();
            for (size_t i = 0; i < n; ++i) {
                if (remainingTimes[i] > 0) {
                    nextArrival = min(nextArrival, orders[i].arrivalTime);
                }
            }

            SchedulerUtils::addSegment(ganttChart, currentTime, nextArrival, -1);
            currentTime = nextArrival;
            continue;
        }

        const size_t index = static_cast<size_t>(selected);
        if (firstStartTimes[index] == -1) {
            firstStartTimes[index] = currentTime;
        }

        long long nextArrival = numeric_limits<long long>::max();
        for (size_t i = 0; i < n; ++i) {
            if (remainingTimes[i] > 0 && orders[i].arrivalTime > currentTime) {
                nextArrival = min(nextArrival, orders[i].arrivalTime);
            }
        }

        const long long timeUntilNextArrival =
            nextArrival == numeric_limits<long long>::max()
                ? remainingTimes[index]
                : nextArrival - currentTime;
        const long long runDuration = min(remainingTimes[index], timeUntilNextArrival);

        SchedulerUtils::addSegment(ganttChart,
                                   currentTime,
                                   currentTime + runDuration,
                                   orders[index].id);

        currentTime += runDuration;
        remainingTimes[index] -= runDuration;

        if (remainingTimes[index] == 0) {
            completionTimes[index] = currentTime;
            ++completedCount;
        }
    }

    return SchedulerUtils::buildResult(
        orders, firstStartTimes, completionTimes, move(ganttChart)
    );
}
