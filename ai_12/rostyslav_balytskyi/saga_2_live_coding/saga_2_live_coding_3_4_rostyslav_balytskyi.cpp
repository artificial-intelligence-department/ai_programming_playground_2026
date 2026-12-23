#include <iostream>

using namespace std;
const int MAX_K = 100;
const int MAX_Name_l = 20;
struct Queue {
    char names[MAX_K][MAX_Name_l];
    int head = 0;
    int count = 0;
    int capacity;

struct Stall
    Queue q;

};

int main() {
    int k, n;
    cin >> k >> n;
    Stall stall;
    stall.q.capacity = k;
}