#include <iostream>
#include <cstring>
using namespace std;

struct Store
{
    char name[20];
    int* goods;
    int total_price = 0;
};

int sumArr(int* arr, int n)
{
    int sum = 0;
    for(int *p = arr; p < arr + n; p++)
    {
        sum = sum + *p;
    }
    return sum;
}

//Тут мала б бути функція сортування масиву бульбашкою
void sortArr();

int main()
{
    int s, p;
    cin >> s >> p;

    Store stores[200];

    for(int i = 0; i < s; i++)
    {
        Store new_store;

        cin >> new_store.name;

        new_store.goods = new int[p];

        for(int j = 0; j < p; j++)
        {
            cin >> new_store.goods[j];
        }

        new_store.total_price = sumArr(new_store.goods, p);

        stores[i] = new_store;
    }

    // Сортуємо бульбашкою масив

    for(int i = 0; i < s; i++)
    {
        cout << stores[i].name << " " << stores[i].total_price << endl;
    }

    for(int i = 0; i < s; i++)
    {
        delete[] stores[i].goods;
    }

}