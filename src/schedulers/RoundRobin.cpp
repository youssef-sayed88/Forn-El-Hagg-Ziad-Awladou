#include "schedulers/RoundRobin.h"
#include "SchedulerUtils.h"
#include <bits/stdc++.h>

using namespace std;

SimulationResult RoundRobin::run(const vector<Order>& orders, long long quantum) {
    if (quantum <= 0) {
        throw invalid_argument("Time quantum must be greater than zero.");
    }

    const size_t n = orders.size();
    vector<size_t> arrivalSequence(n);
    iota(arrivalSequence.begin(), arrivalSequence.end(), 0);

    stable_sort(arrivalSequence.begin(), arrivalSequence.end(),
        [&orders](size_t a, size_t b) {
            return orders[a].arrivalTime < orders[b].arrivalTime;
        }
    );

    vector<long long> remainingTimes(n);
    vector<long long> firstStartTimes(n, -1);
    vector<long long> completionTimes(n, 0);
    for (size_t i = 0; i < n; ++i) {
        remainingTimes[i] = orders[i].burstTime;
    }

    queue<size_t> readyQueue;
    vector<GanttSegment> ganttChart;
    long long currentTime = 0;
    size_t nextArrivalIndex = 0;
    size_t completedCount = 0;

    while (completedCount < n) {
        if (readyQueue.empty() && nextArrivalIndex < n &&
            currentTime < orders[arrivalSequence[nextArrivalIndex]].arrivalTime) {
            const long long nextTime = orders[arrivalSequence[nextArrivalIndex]].arrivalTime;
            SchedulerUtils::addSegment(ganttChart, currentTime, nextTime, -1);
            currentTime = nextTime;
        }

        while (nextArrivalIndex < n &&
               orders[arrivalSequence[nextArrivalIndex]].arrivalTime <= currentTime) {
            readyQueue.push(arrivalSequence[nextArrivalIndex]);
            ++nextArrivalIndex;
        }

        if (readyQueue.empty()) {
            continue;
        }

        const size_t index = readyQueue.front();
        readyQueue.pop();

        if (firstStartTimes[index] == -1) {
            firstStartTimes[index] = currentTime;
        }

        const long long runDuration = min(quantum, remainingTimes[index]);
        SchedulerUtils::addSegment(ganttChart,
                                   currentTime,
                                   currentTime + runDuration,
                                   orders[index].id);

        currentTime += runDuration;
        remainingTimes[index] -= runDuration;

        // New arrivals join the ready queue before the unfinished order is re-queued.
        while (nextArrivalIndex < n &&
               orders[arrivalSequence[nextArrivalIndex]].arrivalTime <= currentTime) {
            readyQueue.push(arrivalSequence[nextArrivalIndex]);
            ++nextArrivalIndex;
        }

        if (remainingTimes[index] > 0) {
            readyQueue.push(index);
        } else {
            completionTimes[index] = currentTime;
            ++completedCount;
        }
    }

    return SchedulerUtils::buildResult(
        orders, firstStartTimes, completionTimes, move(ganttChart)
    );
}
