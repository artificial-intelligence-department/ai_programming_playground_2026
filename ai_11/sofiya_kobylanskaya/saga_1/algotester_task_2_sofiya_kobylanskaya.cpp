// Вогняне дихання

#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// Критерій 16: власна структура даних для зберігання координат точки.
struct Point
{
    double x;
    double y;
};

// Критерій 13: параметри та аргументи функції для обчислення відстані між точками.
double getDistance(Point house, Point dragon)
{
    return sqrt(pow(dragon.x - house.x, 2) + pow(dragon.y - house.y, 2));
}

int main()
{
    Point house;
    cin >> house.x >> house.y;

    int n, k;
    cin >> n >> k;

    // Критерій 17: вказівник для доступу до динамічного масиву точок.
    Point *dragon = new Point[n];

    double distance[100];

    for (int i = 0; i < n; i++)
    {
        cin >> dragon[i].x >> dragon[i].y;

        distance[i] = getDistance(house, dragon[i]);
    }

    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (distance[j] > distance[j + 1])
            {
                double temp = distance[j];
                distance[j] = distance[j + 1];
                distance[j + 1] = temp;
            }
        }
    }

    cout << fixed << setprecision(8);
    cout << distance[k - 1] << endl;

    delete[] dragon;

    return 0;
}