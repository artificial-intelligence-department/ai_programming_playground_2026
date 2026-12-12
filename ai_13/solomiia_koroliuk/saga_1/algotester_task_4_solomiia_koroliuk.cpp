#include <iostream>

using namespace std;

// Своя структура даних — тюльпан як точка з цілими координатами x та y
struct Point {
    int x;
    int y;
};

Point tulips[100005];

// Вказівники — функція отримує адресу структури (Point*) і читає поля через -> без копіювання
int distSquared(Point* p){
    return p->x * p->x + p->y * p->y;
}

int main(){

    int n = 0;
    cin >> n;
    for (int i = 0; i < n; i++){
        cin >> tulips[i].x >> tulips[i].y;
    }

    int minDist = distSquared(&tulips[0]);
    int count = 0;
    for (int i = 0; i < n; i++){
        int d = distSquared(&tulips[i]);
        if (d < minDist){
            minDist = d;
            count = 1;
        } else if (d == minDist){
            count++;
        }
    }

    cout << count << endl;
    return 0;
}