//дороги та міста 0009
#include <iostream>
using namespace std;

struct RoadNetwork {
    int* mainCity;
    int* regionSize;
    int regionsCount;

    RoadNetwork(int cities) {
        mainCity = new int[cities + 1];
        regionSize = new int[cities + 1];
        regionsCount = cities;
        for (int i = 1; i <= cities; i++) {
            mainCity[i] = i;
            regionSize[i] = 1;
        }
    }

    ~RoadNetwork() {
        delete[] mainCity;
        delete[] regionSize;
    }

    int findMainCity(int city) {
        while (mainCity[city] != city) {
            mainCity[city] = mainCity[mainCity[city]];
            city = mainCity[city];
        }
        return city;
    }

    void buildRoad(int cityA, int cityB) {
        int rootA = findMainCity(cityA);
        int rootB = findMainCity(cityB);
        if (rootA == rootB) return;

        if (regionSize[rootA] < regionSize[rootB]) {
            int temp = rootA;
            rootA = rootB;
            rootB = temp;
        }
        mainCity[rootB] = rootA;
        regionSize[rootA] += regionSize[rootB];
        regionsCount--;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int cities, roads;
    if (!(cin >> cities >> roads)) return 0;

    RoadNetwork network(cities);
    for (int i = 0; i < roads; i++) {
        int cityA, cityB;
        cin >> cityA >> cityB;
        network.buildRoad(cityA, cityB);
        cout << network.regionsCount << '\n';
    }

    return 0;
}