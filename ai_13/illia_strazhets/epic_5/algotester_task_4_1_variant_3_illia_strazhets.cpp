/*
Algotester Lab 4. Варіант 3. Розв'язок 1 — засобами STL
(std::partition + std::sort + std::unique).
Автор: Illia Strazhets
Група: AI-13
Завдання: дано масив з N додатних цілих чисел. Розділити його на три частини
за остачею від ділення на 3 (спершу остача 0, потім 1, потім 2). Числа з
парною остачею (0 і 2) відсортувати за зростанням, з остачею 1 — за
спаданням. Видалити всі дублікати й вивести кількість M та сам масив.
*/
#include <iostream>
#include <algorithm>
#include <functional>
using namespace std;

const int MAX = 1000; // за умовою N <= 10^3

// Умова для partition: число ділиться на 3 без остачі
bool isMod0(int x)
{
    return x % 3 == 0;
}

// Умова для partition: остача від ділення на 3 дорівнює 1
bool isMod1(int x)
{
    return x % 3 == 1;
}

// Головна функція: ввід масиву, розбиття на групи, сортування,
// видалення дублікатів і вивід результату
int main()
{
    int n = 0;
    int arr[MAX];

    // Перевірка коректності кількості чисел. Завершуємо з кодом 0:
    // Algotester вважає будь-який інший код помилкою (Run Time Error)
    cin >> n;
    if (cin.fail() || n < 1 || n > MAX)
        return 0;

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
        if (cin.fail())
            return 0;
    }

    // 1. Розбиття на три групи:
    //    [ остача 0 | остача 1 | остача 2 ]
    //    arr       mid1       mid2      arr + n
    int *mid1 = partition(arr, arr + n, isMod0); // остача 0 — на початок
    int *mid2 = partition(mid1, arr + n, isMod1); // серед решти остача 1 — вперед

    // 2. Сортування кожної групи окремо
    sort(arr, mid1);                  // остача 0 — за зростанням
    sort(mid1, mid2, greater<int>()); // остача 1 — за спаданням
    sort(mid2, arr + n);              // остача 2 — за зростанням

    // 3. Видалення дублікатів: однакові числа мають однакову остачу,
    //    тому після сортування вони стоять поруч і unique їх прибирає
    int m = unique(arr, arr + n) - arr; // нова кількість чисел

    // 4. Вивід: у першому рядку M, у другому — числа через пробіл
    cout << m << endl;
    for (int i = 0; i < m; i++)
    {
        if (i > 0)
            cout << " ";
        cout << arr[i];
    }
    cout << endl;

    return 0;
}
