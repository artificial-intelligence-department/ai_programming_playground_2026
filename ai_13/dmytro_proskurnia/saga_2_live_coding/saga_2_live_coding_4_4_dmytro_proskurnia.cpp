#include <iostream>

using namespace std;

const int MIN_IN_DAY = 1440;

struct Time {
    int time{};

    Time operator+(int add) { return Time{ (time + add) % MIN_IN_DAY }; }
    bool operator<(Time t) { return (time < t.time); }
};

std::ostream& operator<<(std::ostream& os, Time t)
{
    int temp = t.time % MIN_IN_DAY;
    string s = "00:00";
    string minutes = to_string(temp % 60);
    temp /= 60;
    string hours = to_string(temp);


    return os << (hours.size() == 1 ? "0" : "") << hours << ":" << (minutes.size() == 1 ? "0" : "") << minutes;
}

enum class STATUS {
    WAIT, ROAD, DONE
};

struct Order {
    Time begin;
    int time{-1};
    STATUS status;
};

int parse_time(string s) {
    int cnt = 0;
    cnt += stoi(s.substr(3, 2));
    cnt += stoi(s.substr(0, 2)) * 60;
    return cnt;
}

Order Depot[1001];

void zBogom() {

    int q; cin >> q;
    while (q--) {
        string operation; cin >> operation;
        if (operation == "NEW") {
            int id; cin >> id;
            Order order;
            string temp; cin >> temp;
            order.begin.time = parse_time(temp);
            int time; cin >> time;
            order.time = time;
            order.status = STATUS::WAIT;
            Depot[id] = order;
        } else if (operation == "NEXT") {
            int id; cin >> id;
            Order& order = Depot[id];
            if (order.status == STATUS::WAIT) {
                order.status = STATUS::ROAD;
            } else if (order.status == STATUS::ROAD) {
                order.status = STATUS::DONE;
            } else if (order.status == STATUS::DONE) {
                cout << "ERROR\n";
            }
        } else if (operation == "INFO") {
            int id; cin >> id;
            Order order = Depot[id];
            cout << order.begin << " " << order.begin + order.time << " ";
            if (order.status == STATUS::WAIT) {
                cout << "WAIT";
            } else if (order.status == STATUS::ROAD) {
                cout << "ROAD";
            } else if (order.status == STATUS::DONE) {
                cout << "DONE";
            }
            cout << "\n";
        } else if (operation == "LATE") {
            string t; cin >> t;
            Time late;
            late.time = parse_time(t);
            int cnt = 0;
            for (int i = 0; i < 1001; i++) {
                Order& order = Depot[i];
                if (order.time == -1 || order.status == STATUS::DONE) continue;
                if (order.begin + order.time < late) cnt++;
            }
            cout << cnt << "\n";
        }
    }

}

int main() {
    int t = 1;
    while (t--) {
        zBogom();
    }

    return 0;
}