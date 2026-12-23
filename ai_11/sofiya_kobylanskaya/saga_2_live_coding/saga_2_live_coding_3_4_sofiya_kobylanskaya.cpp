#include <iostream>
#include <cstring>
using namespace std;

struct Queue
{
    char name[21];
    int head = 0;
    int tail = 0;
};

struct Stall
{
    Queue queue;
};

bool add(Queue *array, int K, int &count)
{
    bool add = false;

    if (count < K)
    {
        if (!(cin >> array[array->tail + 1].name) || strlen(array[array->tail + 1].name) < 1 || strlen(array[array->tail + 1].name) > 20)
        {
            return 1;
        }
    }
}

int main()
{
    Queue queue;
    int K;
    int n;
    if (!(cin >> K) || K < 1 || K > 100)
    {
        return 1;
    }
    if (!(cin >> n) || n < 1 || n > 1000)
    {
        return 1;
    }

    char choice[7];
    Queue *array = new Queue[K];
    int count = 0;

    for (int i = 0; i < n; i++)
    {
        if (!(cin >> choice) || strlen(choice) < 4 || strlen(choice) > 6)
        {
            return 1;
        }

        if (strcmp(choice, "ARRIVE") == 0)
        {
        }
    }
}