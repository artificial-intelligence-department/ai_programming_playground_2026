#include <iostream>
#include <cmath>
#include <string>

using namespace std;

struct Time
{
    int min;
    Time operator+(int m) {
        return {(min+m)%1440};
    }
    bool operator<(Time other) {
        return min < other.min;
    }
};

ostream& operator <<(ostream& out, Time t) {
}

enum Status
{
    Wait,
    ROAD,
    DONE
};

struct Order
{
    Time start;
    int tryvalist;
    Status status;
    bool exists =false;
    Time finish() {
        return start + tryvalist;
    }
};

struct Depot{
    Order orders[1001];
};


int main()
{
    Depot depot;

    int n;
    cin >> n;

    for (int i=0; i < n; i++) {
        string word;
        cin >> word;
        if (word == "NEW") {
            int id, d;
            string time;

            cin >> id >> time >> d;
        }
        else if (word =="NEXT ") {
            int id;
            cin >> id;
        }
        else if (word == "INFO") {
            int id;
            cin >> id;
        }
        else if (word == "LATE") {
            string time;

            cin >>  time;
        }
    }
    return 0;
}