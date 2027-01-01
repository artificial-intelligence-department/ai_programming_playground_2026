#include<iostream>

using namespace std;

enum Status{WAIT, ROAD, DONE};

struct Time{
    int hour;
    int minute;
};

Time operator+(Time a, int b){
    Time c = Time{0, 0};
    c.minute = a.minute+b;
    c.hour += c.minute/60;
    c.minute = c.minute%60;
    c.hour = c.hour%24;
}

bool operator<(Time a, Time b){
    if(a.hour > b.hour){
        return 0;
    }else if(a.hour == b.hour){
        if(a.minute > b.minute){
            return 0;
        }else{
            return 1;
        }
    }else{
        return 0;
    }
}

ostream operator<<(Time a){
    return a.hour << ":" << a.minute;
}

struct Order
{
    int id;
    Time t;
    int d;
    Order* next;
};

int main(){
    int n;
    cin >> n;
    if(n > 1000 || n < 0){
        return 0;
    }
}