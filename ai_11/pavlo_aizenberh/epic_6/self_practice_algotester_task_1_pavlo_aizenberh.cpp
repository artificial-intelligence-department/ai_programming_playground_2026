//	Дороги та міста
#include <iostream>
using namespace std;

struct City {
    int parent;
    int groupSize;
};

int findLeader(const City cities[], int city) {
    while (cities[city].parent != city) {
        city = cities[city].parent;
    }
    return city;
}

int main() {
    int n, m;
    cin >> n >> m;
    City* cities = new City[n + 1];
    for (int i = 1; i <= n; i++) {
        cities[i].parent = i;
        cities[i].groupSize = 1;
    }

    int groups = n;
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        int first = findLeader(cities, a);
        int second = findLeader(cities, b);
        if (first != second) {
            if (cities[first].groupSize < cities[second].groupSize) {
                int temp = first;
                first = second;
                second = temp;
            }
            cities[second].parent = first;
            cities[first].groupSize += cities[second].groupSize;
            groups--;
        }
        cout << groups << '\n';
    }
    delete[] cities;
}
