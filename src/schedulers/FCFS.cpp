#include "schedulers/FCFS.h"
#include "SchedulerUtils.h"
#include <bits/stdc++.h>

using namespace std;

SimulationResult FCFS::run(const vector<Order>& orders) {
    const size_t n = orders.size();
    vector<size_t> sequence(n);
    iota(sequence.begin(), sequence.end(), 0);

    stable_sort(sequence.begin(), sequence.end(),
        [&orders](size_t a, size_t b) {
            return orders[a].arrivalTime < orders[b].arrivalTime;
        }
    );

    vector<long long> firstStartTimes(n, -1);
    vector<long long> completionTimes(n, 0);
    vector<GanttSegment> ganttChart;
    long long currentTime = 0;

    for (const size_t index : sequence) {
        const Order& order = orders[index];

        if (currentTime < order.arrivalTime) {
            SchedulerUtils::addSegment(ganttChart, currentTime, order.arrivalTime, -1);
            currentTime = order.arrivalTime;
        }

        firstStartTimes[index] = currentTime;
        currentTime += order.burstTime;
        completionTimes[index] = currentTime;
        SchedulerUtils::addSegment(ganttChart,
                                   firstStartTimes[index],
                                   completionTimes[index],
                                   order.id);
    }

    return SchedulerUtils::buildResult(
        orders, firstStartTimes, completionTimes, move(ganttChart)
    );
}
