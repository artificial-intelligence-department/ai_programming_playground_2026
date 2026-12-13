#include <iostream>
#include <cmath>

using namespace std;

// Критерій 4: цілочисельна константа (задає степінь піднесення для формули відстані)
const int SQUARE_POWER = 2;

// Критерій 16: своя структура даних (об'єднує координати X та Y точки в одну сутність)
struct Point {
    long long x;
    long long y;
};

// Критерій 17: вказівники (передача структур за адресою, щоб уникнути зайвого копіювання пам'яті)
double calcDistance(const Point* station, const Point* office) {
    double dx = static_cast<double>(office->x - station->x);
    double dy = static_cast<double>(office->y - station->y);

    double dist = sqrt(pow(dx, SQUARE_POWER) + pow(dy, SQUARE_POWER));
    return dist;
}

int main() {
    int n;
    if (!(cin >> n)) return 0;

    // Критерій 2: дійсна змінна (зберігає коефіцієнт масштабування для перерахунку відстані)
    float scaleFactor = 1.0f;
    long long totalKm = 0;
    for (int i = 0; i < n; i++) {
        Point station, office;
        cin >> station.x >> station.y >> office.x >> office.y;

        double roadKm = calcDistance(&station, &office) * scaleFactor;
        totalKm += llround(roadKm);
    }
    cout << totalKm << endl;

    return 0;
}