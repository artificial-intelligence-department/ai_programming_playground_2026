/*
Задача: Дороги та міста
Карпінський Віталій
ШІ-14
*/
#include <iostream>

using namespace std;

struct Country {
    int *leader;
    int *groupSize;
    int regions;
};

void createCountry(Country &countr, int n) {
    countr.regions = n;
    countr.leader = new int[n + 1];
    countr.groupSize = new int[n + 1];

    for (int i = 1; i <= n; i++) {
        countr.leader[i] = i;
        countr.groupSize[i] = 1;
    }
}

int findLeader(const Country &countr, int city) {
    while (city != countr.leader[city]) {
        city = countr.leader[city];
    }
    return city;
}

void buildRoad(Country &countr, int cityA, int cityB) {
    int rootA = findLeader(countr, cityA);
    int rootB = findLeader(countr, cityB);

    if (rootA != rootB) {
        if (countr.groupSize[rootA] < countr.groupSize[rootB]) {
            countr.leader[rootA] = rootB;
            countr.groupSize[rootB] += countr.groupSize[rootA];
        } else {
            countr.leader[rootB] = rootA;
            countr.groupSize[rootA] += countr.groupSize[rootB];
        }
        countr.regions--;
    }
}

void clearCountry(Country &c) {
    delete[] c.leader;
    delete[] c.groupSize;
}

int main() {
    int n, m;
    cin >> n;
    cin >> m;

    Country country;
    createCountry(country, n);

    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a;
        cin >> b;
        buildRoad(country, a, b);
        cout << country.regions << endl;
    }

    clearCountry(country);
    return 0;
}