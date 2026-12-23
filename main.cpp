#include <iostream>
#include <iomanip>
#include <vector>
#include <queue>
#include <string>
#include <cstdlib>
using namespace std;

struct Order {
    int id, arrival, burst, priority;
};

vector<Order> orders = {
    {1, 0, 7, 2},
    {2, 1, 4, 1},
    {3, 2, 9, 3},
    {4, 3, 5, 2},
    {5, 5, 2, 4}
};
int nextId = 6;
int readNumber(string msg, int low, int high) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x && x >= low && x <= high)
            return x;

        if (cin.eof())
            exit(0);

        cout << "Invalid input, try again.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void addOrder() {
    Order o;
    o.id = nextId++;
    o.arrival = readNumber("Arrival time: ", 0, 1000);
    o.burst = readNumber("Burst time: ", 1, 1000);
    o.priority = readNumber("Priority (smaller = higher): ", 0, 1000);
    orders.push_back(o);
    cout << "Order #" << o.id << " added.\n";
}

void removeOrder() {
    if (orders.size() <= 5) {
        cout << "At least 5 orders must remain.\n";
        return;
    }
    int id = readNumber("Order ID to remove: ", 1, 1000000);
    for (int i = 0; i < (int)orders.size(); i++) {
        if (orders[i].id == id) {
            orders.erase(orders.begin() + i);
            cout << "Order removed.\n";
            return;
        }
    }
    cout << "Order not found.\n";
}

void showOrders() {

    cout << left << setw(10) << "ID" << setw(10) << "Arrival"<< setw(10) << "Burst" << setw(10) << "Priority" << "\n";
    for (Order o : orders) {
        cout << setw(10) << o.id << setw(10) << o.arrival
             << setw(10) << o.burst << setw(10) << o.priority << "\n";
    }
}

void printResult(vector<int> timeline) {
    system("cls");
    cout << "\nGANTT CHART\n0";
    for (int t = 0; t < (int)timeline.size(); t++) {
        if (t + 1 == (int)timeline.size() || timeline[t] != timeline[t + 1]) {
            if (timeline[t] == -1)
                cout << " -- [IDLE] -- " << t + 1;
            else
                cout << " -- [" << timeline[t] << "] -- " << t + 1;
        }
    }

    cout << "\n\n" << left << setw(8) << "Order" << setw(9) << "Arrival"
         << setw(8) << "Burst" << setw(10) << "Priority" << setw(8) << "Start"
         << setw(8) << "Finish" << setw(9) << "Waiting" << setw(12) << "Turnaround"
         << setw(9) << "Response" << "\n";

    double totalWaiting = 0, totalTurnaround = 0, totalResponse = 0;

    for (Order o : orders) {
        int start = -1, finish = 0;
        for (int t = 0; t < (int)timeline.size(); t++) {
            if (timeline[t] == o.id) {
                if (start == -1)
                    start = t;
                finish = t + 1;
            }
        }

        int turnaround = finish - o.arrival;
        int waiting = turnaround - o.burst;
        int response = start - o.arrival;

        totalWaiting += waiting;
        totalTurnaround += turnaround;
        totalResponse += response;

        cout << setw(8) << o.id << setw(9) << o.arrival << setw(8) << o.burst
             << setw(10) << o.priority << setw(8) << start << setw(8) << finish
             << setw(9) << waiting << setw(12) << turnaround
             << setw(9) << response << "\n";
    }

    int n = orders.size();
    cout << fixed << setprecision(2);
    cout << "\nAverage waiting time    : " << totalWaiting / n;
    cout << "\nAverage turnaround time : " << totalTurnaround / n;
    cout << "\nAverage response time   : " << totalResponse / n << "\n";
    system("pause");
}

void fcfs() {
    vector<int> timeline;
    vector<bool> finished(orders.size(), false);
    int n = orders.size();
    int done = 0;
    while (done < n) {
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (finished[i] || orders[i].arrival > (int)timeline.size())
                continue;
            if (best == -1 || orders[i].arrival < orders[best].arrival)
                best = i;
        }

        if (best == -1) {
            timeline.push_back(-1);
            continue;
        }
        for (int t = 0; t < orders[best].burst; t++)
            timeline.push_back(orders[best].id);
        finished[best] = true;
        done++;
    }

    printResult(timeline);
}

void sjf() {
    vector<int> timeline;
    vector<bool> finished(orders.size(), false);
    int done = 0;

    while (done < (int)orders.size()) {
        int best = -1;
        for (int i = 0; i < (int)orders.size(); i++) {
            if (finished[i] || orders[i].arrival > (int)timeline.size())
                continue;
            if (best == -1 || orders[i].burst < orders[best].burst ||
                (orders[i].burst == orders[best].burst && orders[i].arrival < orders[best].arrival))
                best = i;
        }

        if (best == -1) {
            timeline.push_back(-1);
            continue;
        }

        for (int t = 0; t < orders[best].burst; t++)
            timeline.push_back(orders[best].id);
        finished[best] = true;
        done++;
    }

    printResult(timeline);
}

void srtf() {
    vector<int> timeline;
    vector<int> remaining;
    for (Order o : orders)
        remaining.push_back(o.burst);
    int done = 0;

    while (done < (int)orders.size()) {
        int best = -1;
        for (int i = 0; i < (int)orders.size(); i++) {
            if (remaining[i] == 0 || orders[i].arrival > (int)timeline.size())
                continue;
            if (best == -1 || remaining[i] < remaining[best] ||
                (remaining[i] == remaining[best] && orders[i].arrival < orders[best].arrival))
                best = i;
        }

        if (best == -1) {
            timeline.push_back(-1);
            continue;
        }

        timeline.push_back(orders[best].id);
        remaining[best]--;
        if (remaining[best] == 0)
            done++;
    }

    printResult(timeline);
}

void priorityScheduling() {
    vector<int> timeline;
    vector<bool> finished(orders.size(), false);
    int done = 0;

    while (done < (int)orders.size()) {
        int best = -1;
        for (int i = 0; i < (int)orders.size(); i++) {
            if (finished[i] || orders[i].arrival > (int)timeline.size())
                continue;
            if (best == -1 || orders[i].priority < orders[best].priority ||
                (orders[i].priority == orders[best].priority && orders[i].arrival < orders[best].arrival))
                best = i;
        }

        if (best == -1) {
            timeline.push_back(-1);
            continue;
        }

        for (int t = 0; t < orders[best].burst; t++)
            timeline.push_back(orders[best].id);
        finished[best] = true;
        done++;
    }

    printResult(timeline);
}

void roundRobin(int quantum) {
    int n = orders.size();
    vector<int> remaining;
    for (Order o : orders)
        remaining.push_back(o.burst);

    vector<int> timeline;
    queue<int> q;
    int done = 0;
    int current = -1;
    int used = 0;

    while (done < n) {
        int time = timeline.size();
        for (int i = 0; i < n; i++) {
            if (orders[i].arrival == time)
                q.push(i);
        }

        if (current != -1 && used == quantum) {
            q.push(current);
            current = -1;
        }

        if (current == -1 && !q.empty()) {
            current = q.front();
            q.pop();
            used = 0;
        }

        if (current == -1) {
            timeline.push_back(-1);
            continue;
        }

        timeline.push_back(orders[current].id);
        remaining[current]--;
        used++;

        if (remaining[current] == 0) {
            done++;
            current = -1;
        }
    }

    printResult(timeline);
}

void runScheduler() {
    system("cls");
    cout << "==============================================\n";
    cout << "             Scheduling Algorithms\n";
    cout << "==============================================\n";
    cout << "  [1]  FCFS\n";
    cout << "  [2]  SJF\n";
    cout << "  [3]  SRTF\n";
    cout << "  [4]  Priority\n";
    cout << "  [5]  Round Robin\n";
    cout << "  [6]  Back\n";
    cout << "==============================================\n";
    int choice = readNumber("Your choice: ", 1, 6);

    if (choice == 1) fcfs();
    else if (choice == 2) sjf();
    else if (choice == 3) srtf();
    else if (choice == 4) priorityScheduling();
    else if (choice == 5) roundRobin(readNumber("Time quantum: ", 1, 1000));
}

void orderManager() {
    while (true) {
        system("cls");
        cout << "\n";
        cout << "==============================================\n";
        cout << "               Order manager \n";
        cout << "==============================================\n";

        showOrders();

        cout << "  [1]  Add New Order\n";
        cout << "  [2]  Remove Order\n";
        cout << "  [3]  Back to Main Menu\n";
        cout << "==============================================\n";

        int choice = readNumber("Your choice: ", 1, 3);

        if (choice == 1) addOrder();
        else if (choice == 2) removeOrder();
        else return;
    }
}

int main() {
    while (true) {
        system("cls");
        cout << "\n";
        cout << "==============================================\n";
        cout << "|       FORN EL HAGG  ZIAD W AWLADOU          |\n";
        cout << "==============================================\n";
        cout << "  [1]  Order Management\n";
        cout << "  [2]  Run Scheduling Algorithm\n";
        cout << "  [3]  Exit\n";
        cout << "==============================================\n";
        int choice = readNumber("Choose an option: ", 1, 3);

        if (choice == 1) orderManager();
        else if (choice == 2) runScheduler();
        else break;
    }
}
