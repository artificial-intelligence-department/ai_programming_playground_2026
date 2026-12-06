/*Задача 0482 - "Дедлайн"
Максімко Павло - СШІ-13*/

#include <iostream>
#include <cstring>

using namespace std;

const int DAYS = 7;
const int NAME_LEN = 20;

int dayIndex(const char *day);

int main()
{
    char day[NAME_LEN];
    int n;
    cin >> day >> n;
    int start = dayIndex(day);

    int count[DAYS];
    for(int i = 0; i < DAYS; i++)
    {
        count[i] = n / DAYS;
    }

    for(int i = 0; i < n % DAYS; i++)
    {
        count[(start + i) % DAYS]++;
    }

    for(int i = 0; i < DAYS; i++)
    {
        cout << count[i] << " ";
    }
    cout << endl;
    return 0;
}

int dayIndex(const char *day)
{
    const char names[DAYS][NAME_LEN] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    for(int i = 0; i < DAYS; i++)
    {
        if(strcmp(day, names[i]) == 0) return i;
    }
    return 0;
}
