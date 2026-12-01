// Practice Task
// Онишко Даніель, ШІ-14

#include <iostream>
#include <iomanip>

using namespace std;

const char PALETTE[] = " .:-=+*#%@";   
const int MAX_SIDE = 20;
const int MAX_BRIGHTNESS = 9;

//памʼять 

int** allocImage(int rows, int cols) {
    int** img = new int*[rows];
    for (int i = 0; i < rows; i++)
        img[i] = new int[cols];
    return img;
}

// Спершу кожен рядок, потім масив вказівників; все обнуляється
void freeImage(int**& img, int rows) {
    if (img == nullptr) return;
    for (int i = 0; i < rows; i++) {
        delete[] img[i];
        img[i] = nullptr;
    }
    delete[] img;
    img = nullptr;
}

// введення

// Зчитує ціле число в межах [lo, hi]. Повертає false, якщо введено  не число або воно виходить за межі.
bool readInRange(int& value, int lo, int hi) {
    if (!(cin >> value)) return false;
    return value >= lo && value <= hi;
}

// допоміжні

void printNumbers(int** img, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (j > 0) cout << ' ';
            cout << img[i][j];
        }
        cout << '\n';
    }
}

void swapPixels(int* a, int* b) {
    int saved = *a;
    *a = *b;
    *b = saved;
}

// Координати першого (в порядку обходу по рядках) мінімуму та максимуму
void findExtremes(int** img, int rows, int cols,
                  int& minRow, int& minCol, int& maxRow, int& maxCol) {
    minRow = minCol = maxRow = maxCol = 0;
    for (int i = 0; i < rows; i++) {
        int* row = img[i];
        for (int j = 0; j < cols; j++) {
            int value = *(row + j);
            // строгі порівняння - залишається перше входження
            if (value < *(img[minRow] + minCol)) { minRow = i; minCol = j; }
            if (value > *(img[maxRow] + maxCol)) { maxRow = i; maxCol = j; }
        }
    }
}

//пункти меню 

// 1. Показати зображення
void showImage(int** img, int rows, int cols) {
    cout << "\nЗображення " << rows << " x " << cols << ":\n";
    printNumbers(img, rows, cols);

    cout << "\nМалюнок:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << PALETTE[img[i][j]];
        cout << '\n';
    }
    cout << "Поточні розміри: " << rows << " x " << cols << '\n';
}

// 2. Статистика яскравості 
void showStatistics(int** img, int rows, int cols) {
    int minRow, minCol, maxRow, maxCol;
    findExtremes(img, rows, cols, minRow, minCol, maxRow, maxCol);

    cout << "\nНайтемніший піксель: " << *(img[minRow] + minCol)
         << " (рядок " << minRow + 1 << ", стовпець " << minCol + 1 << ")\n";
    cout << "Найсвітліший піксель: " << *(img[maxRow] + maxCol)
         << " (рядок " << maxRow + 1 << ", стовпець " << maxCol + 1 << ")\n";

    int total = 0;
    double* rowAverage = new double[rows];
    for (int i = 0; i < rows; i++) {
        int* row = img[i];
        int rowSum = 0;
        for (int j = 0; j < cols; j++)
            rowSum += *(row + j);
        total += rowSum;
        rowAverage[i] = static_cast<double>(rowSum) / cols;
    }

    cout << fixed << setprecision(2)
         << "Середня яскравість: " << static_cast<double>(total) / (rows * cols) << '\n';
    cout << setprecision(1) << "Середня по рядках:";
    for (int i = 0; i < rows; i++)
        cout << ' ' << rowAverage[i];
    cout << '\n';
    cout.unsetf(ios::fixed);
    cout << setprecision(6);

    delete[] rowAverage;
    rowAverage = nullptr;
}

// 3. Інверсія на місці
void invertImage(int** img, int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            img[i][j] = MAX_BRIGHTNESS - img[i][j];

    cout << "\nЯскравість інвертовано.\n";
    printNumbers(img, rows, cols);
}

// 4. Дзеркало по горизонталі на місці: стовпець j <-> стовпець cols-1-j
void mirrorImage(int** img, int rows, int cols) {
    cout << "\nЗображення віддзеркалено.\nПочаткове:\n";
    printNumbers(img, rows, cols);

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols / 2; j++)
            swapPixels(&img[i][j], &img[i][cols - 1 - j]);

    cout << "\nРезультат:\n";
    printNumbers(img, rows, cols);
}

// 5. Поворот на 90 градусів праворуч.
// Перший рядок старого зображення стає останнім стовпцем нового.
int** rotateRight(int** img, int rows, int cols) {
    int** turned = allocImage(cols, rows);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            turned[j][rows - 1 - i] = img[i][j];

    freeImage(img, rows);
    return turned;
}

void rotateImage(int**& img, int& rows, int& cols) {
    img = rotateRight(img, rows, cols);
    int oldRows = rows;
    rows = cols;
    cols = oldRows;

    cout << "\nЗображення повернуто. Нові розміри: " << rows << " x " << cols << '\n';
    printNumbers(img, rows, cols);
}

// головна програма

int main() {
    int rows, cols;

    cout << "Висота зображення (1.." << MAX_SIDE << "): ";
    if (!readInRange(rows, 1, MAX_SIDE)) {
        cout << "Помилка: висота має бути цілим числом від 1 до " << MAX_SIDE << ".\n";
        return 1;
    }
    cout << "Ширина зображення (1.." << MAX_SIDE << "): ";
    if (!readInRange(cols, 1, MAX_SIDE)) {
        cout << "Помилка: ширина має бути цілим числом від 1 до " << MAX_SIDE << ".\n";
        return 1;
    }

    int** img = allocImage(rows, cols);

    cout << "Яскравість пікселів (0.." << MAX_BRIGHTNESS << "):\n";
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            if (!readInRange(img[i][j], 0, MAX_BRIGHTNESS)) {
                cout << "Помилка: піксель [" << i + 1 << ", " << j + 1
                     << "] має бути цілим числом від 0 до " << MAX_BRIGHTNESS << ".\n";
                freeImage(img, rows);
                return 1;
            }

    int choice = -1;
    do {
        cout << "\n----------- МЕНЮ -----------\n"
             << "1. Показати зображення\n"
             << "2. Статистика яскравості\n"
             << "3. Інвертувати яскравість\n"
             << "4. Віддзеркалити по горизонталі\n"
             << "5. Повернути на 90 градусів праворуч\n"
             << "0. Вийти\n"
             << "Ваш вибір: ";

        if (!(cin >> choice)) {
            if (cin.eof()) break;          
            cout << "Потрібно ввести число від 0 до 5.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: showImage(img, rows, cols);      break;
            case 2: showStatistics(img, rows, cols); break;
            case 3: invertImage(img, rows, cols);    break;
            case 4: mirrorImage(img, rows, cols);    break;
            case 5: rotateImage(img, rows, cols);    break;
            case 0: cout << "Завершення роботи.\n";  break;
            default: cout << "Такого пункту немає, оберіть від 0 до 5.\n";
        }
    } while (choice != 0);

    freeImage(img, rows);
    return 0;
}