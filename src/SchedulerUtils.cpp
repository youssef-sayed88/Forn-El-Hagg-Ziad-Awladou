#include "SchedulerUtils.h"
#include <bits/stdc++.h>

using namespace std;

namespace SchedulerUtils {

void addSegment(vector<GanttSegment>& chart,
                long long startTime,
                long long endTime,
                int orderId) {
    if (endTime <= startTime) {
        return;
    }

    if (!chart.empty() &&
        chart.back().orderId == orderId &&
        chart.back().endTime == startTime) {
        chart.back().endTime = endTime;
        return;
    }

    chart.push_back({startTime, endTime, orderId});
}

SimulationResult buildResult(const vector<Order>& orders,
                             const vector<long long>& firstStartTimes,
                             const vector<long long>& completionTimes,
                             vector<GanttSegment> ganttChart) {
    if (firstStartTimes.size() != orders.size() ||
        completionTimes.size() != orders.size()) {
        throw invalid_argument("Scheduling result size does not match the order list.");
    }

    SimulationResult result;
    result.ganttChart = move(ganttChart);
    result.statistics.reserve(orders.size());

    long long totalWaitingTime = 0;
    long long totalTurnaroundTime = 0;
    long long totalResponseTime = 0;

    for (size_t i = 0; i < orders.size(); ++i) {
        const Order& order = orders[i];
        const long long turnaroundTime = completionTimes[i] - order.arrivalTime;
        const long long waitingTime = turnaroundTime - order.burstTime;
        const long long responseTime = firstStartTimes[i] - order.arrivalTime;

        result.statistics.push_back({
            order.id,
            order.arrivalTime,
            order.burstTime,
            order.priority,
            firstStartTimes[i],
            completionTimes[i],
            waitingTime,
            turnaroundTime,
            responseTime
        });

        totalWaitingTime += waitingTime;
        totalTurnaroundTime += turnaroundTime;
        totalResponseTime += responseTime;
    }

    if (!orders.empty()) {
        const double count = static_cast<double>(orders.size());
        result.averageWaitingTime = static_cast<double>(totalWaitingTime) / count;
        result.averageTurnaroundTime = static_cast<double>(totalTurnaroundTime) / count;
        result.averageResponseTime = static_cast<double>(totalResponseTime) / count;
    }

    return result;
}

} // namespace SchedulerUtils
