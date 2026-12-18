#include "OrderManager.h"
#include "schedulers/FCFS.h"
#include "schedulers/Priority.h"
#include "schedulers/RoundRobin.h"
#include "schedulers/SJF.h"
#include "schedulers/SRTF.h"
#include <bits/stdc++.h>

using namespace std;

namespace {

void expect(bool condition, const string& message) {
    if (!condition) {
        throw runtime_error(message);
    }
}

void expectNear(double actual, double expected, const string& message) {
    expect(fabs(actual - expected) < 1e-9, message);
}

vector<Order> sampleOrders() {
    return {
        {1, 0, 5, 2},
        {2, 1, 3, 1},
        {3, 2, 8, 3},
        {4, 4, 2, 2}
    };
}

void testFCFS() {
    const auto orders = sampleOrders();
    const auto result = FCFS::run(orders);
    expect(result.statistics.size() == 4, "FCFS should return one row per order.");
    expect(result.ganttChart.size() == 4, "FCFS should run all four orders in sequence.");
    expect(result.ganttChart[0].orderId == 1 && result.ganttChart[1].orderId == 2,
           "FCFS should preserve arrival order.");
    expectNear(result.averageWaitingTime, 5.5, "FCFS average waiting time is incorrect.");
    expectNear(result.averageTurnaroundTime, 10.0, "FCFS average turnaround time is incorrect.");
}

void testSJF() {
    const auto result = SJF::run(sampleOrders());
    expect(result.ganttChart[0].orderId == 1 &&
           result.ganttChart[1].orderId == 4 &&
           result.ganttChart[2].orderId == 2 &&
           result.ganttChart[3].orderId == 3,
           "SJF execution order is incorrect.");
    expectNear(result.averageWaitingTime, 3.75, "SJF average waiting time is incorrect.");
}

void testPriority() {
    const auto result = Priority::run(sampleOrders());
    expect(result.ganttChart[0].orderId == 1 &&
           result.ganttChart[1].orderId == 2 &&
           result.ganttChart[2].orderId == 4 &&
           result.ganttChart[3].orderId == 3,
           "Priority execution order is incorrect.");
    expectNear(result.averageWaitingTime, 4.0, "Priority average waiting time is incorrect.");
}

void testSRTF() {
    const auto result = SRTF::run(sampleOrders());
    const vector<int> expectedIds{1, 2, 4, 1, 3};
    expect(result.ganttChart.size() == expectedIds.size(), "SRTF should show preemption segments.");
    for (size_t i = 0; i < expectedIds.size(); ++i) {
        expect(result.ganttChart[i].orderId == expectedIds[i], "SRTF execution order is incorrect.");
    }
    expectNear(result.averageWaitingTime, 3.25, "SRTF average waiting time is incorrect.");
}

void testRoundRobin() {
    const auto result = RoundRobin::run(sampleOrders(), 2);
    const vector<int> expectedIds{1, 2, 3, 1, 4, 2, 3, 1, 3};
    expect(result.ganttChart.size() == expectedIds.size(), "Round Robin segment count is incorrect.");
    for (size_t i = 0; i < expectedIds.size(); ++i) {
        expect(result.ganttChart[i].orderId == expectedIds[i], "Round Robin execution order is incorrect.");
    }
    expectNear(result.averageWaitingTime, 7.0, "Round Robin average waiting time is incorrect.");
}

void testManagerAndReadOnlySchedulers() {
    OrderManager manager;
    expect(manager.getOrders().size() >= 5,
           "Manager should start with at least five default orders.");
    expect(manager.getOrders()[0].id == 1 && manager.getOrders()[4].id == 5,
           "The five default orders should have IDs 1 through 5.");
    expect(manager.addOrder({10, 0, 4, 1}), "Manager should add a new order.");
    expect(manager.addOrder({11, 1, 2, 2}), "Manager should add another order.");
    expect(!manager.addOrder({10, 5, 1, 9}), "Manager should reject duplicate IDs.");

    const auto before = manager.getOrders();
    (void)FCFS::run(manager.getOrders());
    (void)SJF::run(manager.getOrders());
    (void)SRTF::run(manager.getOrders());
    (void)Priority::run(manager.getOrders());
    (void)RoundRobin::run(manager.getOrders(), 1);
    const auto& after = manager.getOrders();

    expect(after.size() == before.size(), "Schedulers must not add or remove manager orders.");
    for (size_t i = 0; i < before.size(); ++i) {
        expect(after[i].id == before[i].id &&
               after[i].arrivalTime == before[i].arrivalTime &&
               after[i].burstTime == before[i].burstTime &&
               after[i].priority == before[i].priority,
               "Schedulers must not modify the manager's original orders.");
    }

    expect(manager.removeOrder(10), "Manager should remove an existing order.");
    expect(!manager.removeOrder(10), "Manager should report when an order is missing.");
    expect(manager.getOrders().size() == before.size() - 1,
           "Manager should remove only the requested order.");
    expect(manager.removeOrder(11), "Manager should remove an order while more than five remain.");
    expect(manager.getOrders().size() == 5, "Manager should keep five orders after removal.");
    expect(!manager.removeOrder(1), "Manager must not allow removing an order when only five remain.");
    expect(manager.getOrders().size() == 5, "Manager must never go below five orders.");
}

void testIdlePeriodsAndEmptyInput() {
    const vector<Order> orders{{1, 5, 2, 1}, {2, 10, 1, 2}};
    const auto result = FCFS::run(orders);
    expect(result.ganttChart.size() == 4, "FCFS should display both idle periods and order segments.");
    expect(result.ganttChart[0].orderId == -1 && result.ganttChart[0].startTime == 0 &&
           result.ganttChart[0].endTime == 5,
           "Initial idle segment is incorrect.");
    expect(result.ganttChart[2].orderId == -1, "Idle segment between orders is missing.");

    const vector<Order> empty;
    const auto emptyResult = SJF::run(empty);
    expect(emptyResult.statistics.empty() && emptyResult.ganttChart.empty(),
           "Schedulers should handle an empty order list.");
    expectNear(emptyResult.averageWaitingTime, 0.0, "Empty result average should be zero.");
}

} // namespace

int main() {
    try {
        testFCFS();
        testSJF();
        testPriority();
        testSRTF();
        testRoundRobin();
        testManagerAndReadOnlySchedulers();
        testIdlePeriodsAndEmptyInput();
        cout << "All scheduler tests passed.\n";
        return EXIT_SUCCESS;
    } catch (const exception& error) {
        cerr << "Test failed: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
