#include "OrderManager.h"
#include "schedulers/FCFS.h"
#include "schedulers/Priority.h"
#include "schedulers/RoundRobin.h"
#include "schedulers/SJF.h"
#include "schedulers/SRTF.h"
#include <bits/stdc++.h>

using namespace std;

namespace {

template <typename T>
bool readNumber(const string& prompt, T& value, T minimum,
                T maximum = numeric_limits<T>::max()) {
    static_assert(is_arithmetic<T>::value, "T must be numeric");

    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return false;
        }

        istringstream input(line);
        T candidate{};
        char extra{};
        if ((input >> candidate) && !(input >> extra) &&
            candidate >= minimum && candidate <= maximum) {
            value = candidate;
            return true;
        }

        cout << "Invalid input. Please enter a number in the allowed range.\n";
    }
}

void clearTerminal() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseAndClearTerminal() {
    cout << "\nPress Enter to return to the main menu...";
    string line;
    getline(cin, line);
    clearTerminal();
}

void printMainMenu() {
    clearTerminal();
    cout << "\n==============================================\n"
              << "             Forn-El-Hagg-Ziad-Awladou       \n"
              << "==============================================\n"
              << "1. Add order\n"
              << "2. Remove order\n"
              << "3. Display orders\n"
              << "4. Run scheduling algorithm\n"
              << "5. Exit\n"
              << "----------------------------------------------\n";
}

void displayOrders(const vector<Order>& orders) {
    clearTerminal();
    if (orders.empty()) {
        cout << "There are no orders in the oven queue.\n";
        return;
    }

    cout << "\nCurrent orders (stored in insertion order):\n";
    cout << left
              << setw(10) << "Order ID"
              << setw(16) << "Arrival"
              << setw(16) << "Burst"
              << setw(12) << "Priority" << '\n';
    cout << string(54, '-') << '\n';

    for (const Order& order : orders) {
        cout << left
                  << setw(10) << order.id
                  << setw(16) << order.arrivalTime
                  << setw(16) << order.burstTime
                  << setw(12) << order.priority << '\n';
    }
}

void addOrder(OrderManager& manager, int& nextOrderId) {
    long long arrivalTime{};
    long long burstTime{};
    int priority{};
    clearTerminal();
    if (!readNumber("Arrival time (0 or greater): ", arrivalTime, 0LL, 1000000000LL) ||
        !readNumber("Baking time / Burst time (greater than 0): ", burstTime, 1LL, 1000000000LL) ||
        !readNumber("Priority (smaller number means higher priority): ",
                    priority, numeric_limits<int>::min(),
                    numeric_limits<int>::max())) {
        return;
    }

    const Order order{nextOrderId, arrivalTime, burstTime, priority};
    if (manager.addOrder(order)) {
        cout << "Order #" << nextOrderId << " added successfully.\n";
        ++nextOrderId;
    } else {
        cout << "Could not add the order. Check its values and ID.\n";
    }
}

void removeOrder(OrderManager& manager) {
    clearTerminal();
    if (manager.getOrders().size() <= 5) {
        cout << "At least five orders must remain in the oven queue.\n";
        return;
    }

    int orderId{};
    if (!readNumber("Enter the order ID to remove: ", orderId, 1,
                    numeric_limits<int>::max())) {
        return;
    }

    if (manager.removeOrder(orderId)) {
        cout << "Order #" << orderId << " removed successfully.\n";
    } else {
        cout << "Order #" << orderId << " was not found.\n";
    }
}

void printSimulationResult(const SimulationResult& result) {
    clearTerminal();
    if (result.statistics.empty()) {
        cout << "There are no orders to schedule.\n";
        return;
    }

    cout << "\nGANTT CHART\n";
    cout << result.ganttChart.front().startTime;
    for (const GanttSegment& segment : result.ganttChart) {
        if (segment.orderId == -1) {
            cout << " -- [IDLE] -- " << segment.endTime;
        } else {
            cout << " -- [O" << segment.orderId << "] -- " << segment.endTime;
        }
    }

    cout << "\n\nORDER STATISTICS\n";
    cout << left
              << setw(10) << "Order"
              << setw(10) << "Arrival"
              << setw(10) << "Burst"
              << setw(10) << "Priority"
              << setw(12) << "Start"
              << setw(12) << "Finish"
              << setw(12) << "Waiting"
              << setw(14) << "Turnaround"
              << setw(12) << "Response" << '\n';
    cout << string(102, '-') << '\n';

    for (const OrderStatistics& stat : result.statistics) {
        cout << left
                  << setw(10) << ("O" + to_string(stat.orderId))
                  << setw(10) << stat.arrivalTime
                  << setw(10) << stat.burstTime
                  << setw(10) << stat.priority
                  << setw(12) << stat.startTime
                  << setw(12) << stat.completionTime
                  << setw(12) << stat.waitingTime
                  << setw(14) << stat.turnaroundTime
                  << setw(12) << stat.responseTime << '\n';
    }

    cout << fixed << setprecision(2)
              << "\nAverage waiting time    : " << result.averageWaitingTime
              << "\nAverage turnaround time : " << result.averageTurnaroundTime
              << "\nAverage response time   : " << result.averageResponseTime
              << "\n";
}

void runScheduler(const OrderManager& manager) {
    const vector<Order>& orders = manager.getOrders();
    clearTerminal();
    if (orders.empty()) {
        cout << "Add at least one order before running a scheduler.\n";
        return;
    }

    cout << "\nChoose a scheduling algorithm:\n"
              << "1. FCFS \n"
              << "2. SJF \n"
              << "3. SRTF \n"
              << "4. Priority \n"
              << "5. Round Robin\n"
              << "6. Back\n";

    int choice{};
    if (!readNumber("Your choice: ", choice, 1, 6)) {
        return;
    }
    clearTerminal();
    SimulationResult result;
    switch (choice) {
        case 1:
            result = FCFS::run(orders);
            cout << "\nRunning FCFS...\n";
            break;
        case 2:
            result = SJF::run(orders);
            cout << "\nRunning SJF (Non-Preemptive)...\n";
            break;
        case 3:
            result = SRTF::run(orders);
            cout << "\nRunning SRTF (Preemptive)...\n";
            break;
        case 4:
            result = Priority::run(orders);
            cout << "\nRunning Priority Scheduling (Non-Preemptive)...\n";
            break;
        case 5: {
            long long quantum{};
            if (!readNumber("Time quantum (greater than 0): ", quantum, 1LL, 1000000000LL)) {
                return;
            }
            result = RoundRobin::run(orders, quantum);
            cout << "\nRunning Round Robin with quantum = " << quantum << "...\n";
            break;
        }
        case 6:
            return;
        default:
            return;
    }

    printSimulationResult(result);
    cout << "\nThe original order list was not changed.\n";
}

} // namespace

int main() {
    OrderManager manager;
    int nextOrderId = 1;
    for (const Order& order : manager.getOrders()) {
        nextOrderId = max(nextOrderId, order.id + 1);
    }

    while (true) {
        printMainMenu();
        int choice{};
        if (!readNumber("Choose an option: ", choice, 1, 5)) {
            cout << "\nInput closed. Exiting Bread Oven Simulator.\n";
            break;
        }

        switch (choice) {
            case 1:
                addOrder(manager, nextOrderId);
                break;
            case 2:
                removeOrder(manager);
                break;
            case 3:
                displayOrders(manager.getOrders());
                break;
            case 4:
                runScheduler(manager);
                break;
            case 5:
                cout << "Thank you for using Bread Oven Simulator.\n";
                return 0;
        }
        pauseAndClearTerminal();
    }

    return 0;
}
