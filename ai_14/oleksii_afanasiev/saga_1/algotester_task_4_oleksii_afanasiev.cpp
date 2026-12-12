#include <iostream>
using namespace std;

// 16. Власна структура даних для збереження інформації про екзамен
struct Exam
{
    int l;
    int r;
};

int main()
{
    int n;
    int sum = 0;
    int maxDiff = 0;

    cin >> n;

    // 6. Одновимірний динамічний масив структур
    // 17. Вказівник на перший елемент масиву
    Exam* exams = new Exam[n];

    for(int i = 0; i < n; i++)
    {
        cin >> exams[i].l >> exams[i].r;
    }

    for(int i = 0; i < n; i++)
    {
        sum += exams[i].l;

        int diff = exams[i].r - exams[i].l;

        if(diff > maxDiff)
        {
            maxDiff = diff;
        }
    }

    cout << sum + maxDiff << endl;
    delete[] exams;

    return 0;
}