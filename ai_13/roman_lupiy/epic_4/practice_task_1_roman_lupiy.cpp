// Редактор монохромного зображення (Epic 4 - Practice Task)
// Динамічний двовимірний масив int **, лише cin / cout.
#include <iostream>
using namespace std;

const int MAX_SIZE = 20;                    // максимальні висота і ширина
const int MAX_BRIGHT = 9;                   // максимальна яскравість
const char PALETTE[] = " .:-=+*#%@";        // символ відповідає яскравості

// ---------- допоміжні функції ----------

// Безпечне зчитування цілого числа: приймає лише [-]цифри.
// Повертає false при нечисловому вводі або кінці вводу.
bool readInt(int &value)
{
    char token[16];
    cin.width(16);                       // не більше 15 символів + '\0'
    if (!(cin >> token))
        return false;
    int i = 0;
    bool negative = false;
    if (token[0] == '-')
    {
        negative = true;
        i = 1;
    }
    if (token[i] == '\0' || token[0] == '\0')
        return false;
    int result = 0;
    int digits = 0;
    for (; token[i] != '\0'; i++)
    {
        if (token[i] < '0' || token[i] > '9')
            return false;
        if (++digits > 6)                // надто довге число
            return false;
        result = result * 10 + (token[i] - '0');
    }
    value = negative ? -result : result;
    return true;
}

// Виділення пам'яті під зображення rows x cols
int** allocateImage(int rows, int cols)
{
    int **img = new int*[rows];
    for (int i = 0; i < rows; i++)
        img[i] = new int[cols];
    return img;
}

// Звільнення: спершу кожен рядок, потім масив вказівників; обнулення
void freeImage(int **&img, int rows)
{
    if (img == nullptr)
        return;
    for (int i = 0; i < rows; i++)
    {
        delete[] img[i];
        img[i] = nullptr;
    }
    delete[] img;
    img = nullptr;
}

// Обмін двох пікселів за адресами
void swapPixels(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

// Координати найтемнішого й найсвітлішого пікселів (перші в порядку обходу)
void findExtremes(int **img, int rows, int cols,
                  int &minRow, int &minCol, int &maxRow, int &maxCol)
{
    minRow = maxRow = 0;
    minCol = maxCol = 0;
    int minVal = *img[0];
    int maxVal = *img[0];
    for (int i = 0; i < rows; i++)
    {
        int *row = img[i];
        for (int j = 0; j < cols; j++)
        {
            if (*(row + j) < minVal)
            {
                minVal = *(row + j);
                minRow = i;
                minCol = j;
            }
            if (*(row + j) > maxVal)
            {
                maxVal = *(row + j);
                maxRow = i;
                maxCol = j;
            }
        }
    }
}

// ---------- пункти меню ----------

// 1. Показати зображення
void showImage(int **img, int rows, int cols)
{
    cout << "Зображення " << rows << " x " << cols << ":" << endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (j > 0)
                cout << " ";
            cout << img[i][j];
        }
        cout << endl;
    }
    cout << endl << "Малюнок:" << endl;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            cout << PALETTE[img[i][j]];
        cout << endl;
    }
    cout << "Розміри: " << rows << " x " << cols << endl;
}

// 2. Статистика яскравості (обхід рядків через вказівник)
void showStatistics(int **img, int rows, int cols)
{
    int minRow, minCol, maxRow, maxCol;
    findExtremes(img, rows, cols, minRow, minCol, maxRow, maxCol);

    cout << "Найтемніший піксель: " << *(img[minRow] + minCol)
         << " (рядок " << minRow + 1 << ", стовпець " << minCol + 1 << ")" << endl;
    cout << "Найсвітліший піксель: " << *(img[maxRow] + maxCol)
         << " (рядок " << maxRow + 1 << ", стовпець " << maxCol + 1 << ")" << endl;

    double *rowAvg = new double[rows];
    long total = 0;
    for (int i = 0; i < rows; i++)
    {
        int *row = img[i];
        long sum = 0;
        for (int j = 0; j < cols; j++)
            sum += *(row + j);
        total += sum;
        rowAvg[i] = (double)sum / cols;
    }

    cout << fixed;
    cout.precision(2);
    cout << "Середня яскравість: " << (double)total / ((long)rows * cols) << endl;
    cout.precision(1);
    cout << "Середня по рядках:";
    for (int i = 0; i < rows; i++)
        cout << " " << rowAvg[i];
    cout << endl;

    delete[] rowAvg;
    rowAvg = nullptr;
}

// 3. Інверсія (на місці)
void invertImage(int **img, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            img[i][j] = MAX_BRIGHT - img[i][j];
}

// 4. Віддзеркалення по горизонталі (на місці)
void mirrorImage(int **img, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols / 2; j++)
            swapPixels(&img[i][j], &img[i][cols - 1 - j]);
}

// 5. Поворот на 90 градусів праворуч: новий масив cols x rows.
// Спершу переносимо пікселі, і лише потім звільняємо старий масив.
int** rotateRight(int **img, int rows, int cols)
{
    int **result = allocateImage(cols, rows);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            result[j][rows - 1 - i] = img[i][j];
    freeImage(img, rows);
    return result;
}

// ---------- головна програма ----------
int main()
{
    int rows, cols;

    cout << "Висота зображення: ";
    if (!readInt(rows))
    {
        cout << "Помилка: потрібно ввести ціле число." << endl;
        return 1;
    }
    if (rows < 1 || rows > MAX_SIZE)
    {
        cout << "Помилка: висота має бути від 1 до " << MAX_SIZE << "." << endl;
        return 1;
    }

    cout << "Ширина зображення: ";
    if (!readInt(cols))
    {
        cout << "Помилка: потрібно ввести ціле число." << endl;
        return 1;
    }
    if (cols < 1 || cols > MAX_SIZE)
    {
        cout << "Помилка: ширина має бути від 1 до " << MAX_SIZE << "." << endl;
        return 1;
    }

    int **img = allocateImage(rows, cols);

    cout << "Яскравість пікселів (0.." << MAX_BRIGHT << "):" << endl;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
        {
            int v;
            if (!readInt(v))
            {
                cout << "Помилка: яскравість має бути цілим числом." << endl;
                freeImage(img, rows);
                return 1;
            }
            if (v < 0 || v > MAX_BRIGHT)
            {
                cout << "Помилка: яскравість має бути від 0 до " << MAX_BRIGHT << "." << endl;
                freeImage(img, rows);
                return 1;
            }
            img[i][j] = v;
        }

    int choice;
    do
    {
        cout << endl
             << "Меню:" << endl
             << "1 - Показати зображення" << endl
             << "2 - Статистика яскравості" << endl
             << "3 - Інвертувати яскравість" << endl
             << "4 - Віддзеркалити по горизонталі" << endl
             << "5 - Повернути на 90 градусів праворуч" << endl
             << "0 - Вийти" << endl
             << "Ваш вибір: ";

        if (!readInt(choice))
        {
            if (!cin)                       // кінець вводу
            {
                cout << endl;
                break;
            }
            cout << "Помилка: введіть число від 0 до 5." << endl;
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
            showImage(img, rows, cols);
            break;
        case 2:
            showStatistics(img, rows, cols);
            break;
        case 3:
            invertImage(img, rows, cols);
            cout << "Яскравість інвертовано." << endl;
            break;
        case 4:
            mirrorImage(img, rows, cols);
            cout << "Зображення віддзеркалено." << endl;
            break;
        case 5:
            img = rotateRight(img, rows, cols);
            {
                int t = rows;
                rows = cols;
                cols = t;
            }
            cout << "Зображення повернуто. Нові розміри: " << rows << " x " << cols << endl;
            break;
        case 0:
            break;
        default:
            cout << "Помилка: такого пункту меню немає (0..5)." << endl;
        }
    } while (choice != 0);

    freeImage(img, rows);
    cout << "Роботу завершено." << endl;
    return 0;
}
