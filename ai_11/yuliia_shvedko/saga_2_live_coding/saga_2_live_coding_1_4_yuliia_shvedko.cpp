#include <iostream>
#include <cstring>
using namespace std;

struct Prescription {
    char name[21];
    int qty;
};

struct Decue {
    Prescription p[1000];
    int head;
    int tail;
};

struct Pharmacy {
    Decue queue;
    int a;
    int b;
};

void push_last (Pharmacy &pha, char name[21], int qty) {
    if (pha.b == 0) {
        strcpy(pha.queue.p[pha.queue.tail].name, name);
        pha.queue.p[pha.queue.tail].qty = qty;
        pha.b++;
    } else {
        strcpy(pha.queue.p[pha.queue.tail + 1].name, name);
        pha.queue.p[pha.queue.tail + 1].qty = qty;
        pha.queue.tail++;
        pha.b++;
    }
}

void push_first (Pharmacy &pha, char name[21], int qty) {
    if (pha.b == 0) {
        strcpy(pha.queue.p[pha.queue.head].name, name);
        pha.queue.p[pha.queue.head].qty = qty;
        pha.b++;
    } else {
        strcpy(pha.queue.p[pha.queue.head - 1].name, name);
        pha.queue.p[pha.queue.head - 1].qty = qty;
        pha.queue.head--;
        pha.b++;
    }
}

void pop (Pharmacy &pha) {
    pha.queue.head++;
    pha.b--;
    pha.a++;
}

int main() {
    int n;
    cin >> n;
    if (cin.fail() || n < 1 || n > 1000) {
        cout << "Incorrect input." << endl;
        return 0;
    }
    Pharmacy pha;
    pha.b = 0;
    pha.a = 0;
    pha.queue.tail = 500;
    pha.queue.head = 500;
    for (int i = 0; i < n; i++) {
        char cmd[10];
        cin >> cmd;
        if (strcmp(cmd, "ADD") == 0) {
            char name[21];
            int qty;
            cin >> name >> qty;
            if (cin.fail() || qty < 1 || qty > 100) {
                cout << "Incorrect input." << endl;
                return 0;
            }
            push_last (pha, name, qty);
        } else if (strcmp(cmd, "STAT") == 0) {
            cout << pha.a << " " << pha.b << endl;
        } else if (strcmp(cmd, "URGENT") == 0) {
            char name[21];
            int qty;
            cin >> name >> qty;
            if (cin.fail() || qty < 1 || qty > 100) {
                cout << "Incorrect input." << endl;
                return 0;
            }
            push_first (pha, name, qty);
        } else if (strcmp(cmd, "GIVE") == 0) {
            if (pha.b == 0) cout << "EMPTY" << endl;
            else {cout << pha.queue.p[pha.queue.head].name << " " << pha.queue.p[pha.queue.head].qty << endl;
            pop (pha);}
        } else if (strcmp(cmd, "PRINT") == 0) {
            if (pha.b == 0) cout << "EMPTY" << endl;
            else {
                for (int i = pha.queue.head; i <= pha.queue.tail; i++) {
                    cout << pha.queue.p[i].name << " " << pha.queue.p[i].qty << endl;
                }
            }
        }
    }
    return 0;
}