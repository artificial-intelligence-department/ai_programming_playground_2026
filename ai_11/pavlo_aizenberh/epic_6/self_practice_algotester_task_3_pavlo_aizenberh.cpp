//На краю світу
#include <iostream>
#include <cmath>
#include <string>
using namespace std;

struct City {
    string name;
    long double latitude;
    long double longitude;
    long double total = 0;
};

long double distanceBetween(const City& a, const City& b) {
    long double delta = b.longitude - a.longitude;
    long double cosine = sin(a.latitude) * sin(b.latitude) + cos(a.latitude) * cos(b.latitude) * cos(delta);
    long double x = cos(b.latitude) * sin(delta);
    long double y = cos(a.latitude) * sin(b.latitude) - sin(a.latitude) * cos(b.latitude) * cos(delta);
    return atan2(hypot(x, y), cosine);
}

int main() {
    int n;
    cin >> n;
    City cities[500];
    const long double radians = acos(-1.0L) / 180;
    for (int i = 0; i < n; i++) {
        cin >> cities[i].name >> cities[i].latitude >> cities[i].longitude;
        cities[i].latitude *= radians;
        cities[i].longitude *= radians;
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            long double distance = distanceBetween(cities[i], cities[j]);
            cities[i].total += distance;
            cities[j].total += distance;
        }
    }
    int farthest = 0;
    for (int i = 1; i < n; i++) {
        if (cities[i].total > cities[farthest].total) {
            farthest = i;
        }
    }
    cout << cities[farthest].name << '\n';
}
