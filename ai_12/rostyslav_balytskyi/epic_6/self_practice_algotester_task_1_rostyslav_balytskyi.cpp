#include <iostream>

using namespace std;

// Дорожня мережа країни
struct RoadNetwork {
    int main_city[100005]; // головне місто для кожної групи
    int group_size[100005]; // скільки міст входить у групу
    int groups_count;      // скільки всього окремих груп у країні

    // Початок: n міст, доріг ще немає
    void setup_cities(int n) {
        groups_count = n;
        for (int i = 1; i <= n; i++) {
            main_city[i] = i;
            group_size[i] = 1;
        }
    }

    // Головне місто групи, до якої належить city
    int get_main_city(int city) {
        if (city == main_city[city]) {
            return city;
        }
        return main_city[city] = get_main_city(main_city[city]);
    }

    // Побудувати дорогу між містами a та b
    void build_road(int a, int b) {
        a = get_main_city(a);
        b = get_main_city(b);
        
        if (a != b) {
            if (group_size[a] < group_size[b]) {
                int temp = a;
                a = b;
                b = temp;
            }
            main_city[b] = a;
            group_size[a] += group_size[b];
            groups_count--; // дві окремі групи з'єдналися в одну
        }
    }
};

// Дорога між двома містами
struct Road {
    int city_a;
    int city_b;
};

RoadNetwork country;

int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;

    country.setup_cities(n);

    for (int i = 0; i < m; i++) {
        Road road;
        cin >> road.city_a >> road.city_b;
        
        country.build_road(road.city_a, road.city_b);
        cout << country.groups_count << endl;
    }

    return 0;
}