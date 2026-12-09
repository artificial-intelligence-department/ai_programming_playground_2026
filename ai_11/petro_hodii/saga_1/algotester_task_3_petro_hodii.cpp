#include <iostream>
#include <cmath>

using namespace std;

struct Road { //Використовую власну структуру даних для ефективного зберігання координат
    int x1, y1;
    int x2, y2;
};

int length(Road r){
        int dx = r.x2 - r.x1;
        int dy = r.y2 - r.y1;
        return int(llround(sqrt(double(dx * dx + dy * dy))));
}

int calcDist(int remaining) {
    if (remaining == 0) {
        return 0;
    }

    Road r;
    cin >> r.x1 >> r.y1 >> r.x2 >> r.y2;

    return length(r) + calcDist(remaining - 1); //Використовую рекурсивну функцію для рекурсивного обчислення загальної відстані
}

int main() {
    int n;
    cin >> n;

    cout << calcDist(n) << endl;
    
    return 0;
}