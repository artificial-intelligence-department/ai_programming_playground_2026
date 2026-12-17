/*
Algotester Lab 5. Варіант 2.
Автор: Illia Strazhets
Група: AI-13
Завдання: печера висотою N і шириною M складається з пустоти (O), піску (S)
та каміння (X). Після землетрусу весь пісок сиплеться вниз на найнижчу
порожню клітинку, але не може пролетіти крізь каміння. Вивести стан печери
після землетрусу.

Алгоритм: стовпці незалежні. Ідемо стовпцем знизу вгору й пам'ятаємо
freeRow — найнижчий рядок, куди може впасти наступна піщинка:
- X: нижче каменя пісок уже не впаде, тому freeRow = рядок над каменем;
- S: піщинка переміщується в freeRow, freeRow піднімається на 1;
- O: нічого не змінюється.
*/
#include <iostream>
using namespace std;

const int MAX = 1000; // за умовою 1 <= N, M <= 1000

// Глобально: 10^6 символів завеликі для стеку main(); +1 для '\0'
char cave[MAX][MAX + 1];

// Осипає пісок в одному стовпці печери висотою n
void dropSand(int column, int n)
{
    int freeRow = n - 1; // спочатку вільне дно
    for (int row = n - 1; row >= 0; row--)
    {
        if (cave[row][column] == 'X')
        {
            freeRow = row - 1;
        }
        else if (cave[row][column] == 'S')
        {
            cave[row][column] = 'O'; // порядок важливий: freeRow може дорівнювати row
            cave[freeRow][column] = 'S';
            freeRow--;
        }
    }
}

// Головна функція: ввід печери, осипання кожного стовпця, вивід
int main()
{
    ios::sync_with_stdio(false); // прискорення: до 10^6 символів
    cin.tie(nullptr);

    int n = 0, m = 0;
    cin >> n >> m;
    // Код завершення 0: інакше Algotester зарахує Run Time Error
    if (cin.fail() || n < 1 || n > MAX || m < 1 || m > MAX)
        return 0;

    for (int i = 0; i < n; i++)
    {
        cin.width(MAX + 1); // не більше MAX символів і '\0'
        cin >> cave[i];
    }

    for (int j = 0; j < m; j++)
        dropSand(j, n);

    for (int i = 0; i < n; i++)
        cout << cave[i] << "\n";
    return 0;
}
