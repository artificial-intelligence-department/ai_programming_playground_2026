#include <iostream>
#include <cctype>
#include <cstring>

using namespace std;

const int MAX = 100;
const int MIN = 1;
const int SYMB = 22;

struct Customer {
    char name[SYMB];
    int count;
};

struct Queue {
    Customer customer;
    Queue *next = nullptr;
};

struct Shop {
    Queue regular_queue;
    Queue express_queue;
};

bool validInt(int &value, int max, int min);
void memoryClear();

int main()
{
    int n;
    if(!validInt(n, MAX, MIN))
    {
        cout << "Помилка: Некоректне введення!\n";
        return 1;
    }

    memoryClear();
    return 0;
}

bool validInt(int &value, int max, int min)
{
    long long m;
    int input = scanf("%lld", &m);
    if(input == 0 || input == -1) return false;
    if(m < min || m > max) return false;
    value = (int)m;
    return true;
}


void memoryClear()
{
    return;
}