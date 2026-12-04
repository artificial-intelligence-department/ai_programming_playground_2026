#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int MAX_SIZE = 20;
const char PALETTE[] = " .:-=+*#%@";

//Введення 
// Зчитує ціле число як токен; false, якщо ввід не є цілим числом
bool readInt(int &value) {
    string s;
    if (!(cin >> s)) return false;
    size_t start = (s[0] == '-' || s[0] == '+') ? 1 : 0;
    if (start == s.size() || s.size() - start > 9) return false;
    for (size_t i = start; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    value = stoi(s);
    return true;
}

//Памʼять
int **allocImage(int rows, int cols) {
    int **img = new int *[rows];
    for (int i = 0; i < rows; i++)
        img[i] = new int[cols]();
    return img;
}

void freeImage(int **&img, int rows) {
    if (img == nullptr) return;
    for (int i = 0; i < rows; i++) {
        delete[] img[i];
        img[i] = nullptr;
    }
    delete[] img;
    img = nullptr;
}

void printTable(int **img, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (j > 0) cout << ' ';
            cout << img[i][j];
        }
        cout << '\n';
    }
}

void swapPixels(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void findExtremes(int **img, int rows, int cols,
                  int &minRow, int &minCol, int &maxRow, int &maxCol) {
    minRow = maxRow = 0;
    minCol = maxCol = 0;
    int minVal = *(img[0]);
    int maxVal = *(img[0]);
    for (int i = 0; i < rows; i++) {
        int *row = img[i];
        for (int j = 0; j < cols; j++) {
            int v = *(row + j);
            if (v < minVal) { minVal = v; minRow = i; minCol = j; } 
            if (v > maxVal) { maxVal = v; maxRow = i; maxCol = j; }
        }
    }
}

int **rotateRight(int **img, int rows, int cols) {
    int **res = allocImage(cols, rows);      
    for (int j = 0; j < cols; j++)           // обхід зі зміною порядку індексів
        for (int i = 0; i < rows; i++)
            res[j][rows - 1 - i] = img[i][j];
    freeImage(img, rows);                    // старий звільняємо після перенесення
    return res;
}

//Пункти меню
void showImage(int **img, int rows, int cols) {
    cout << "Зображення " << rows << " x " << cols << ":\n";
    printTable(img, rows, cols);
    cout << "Малюнок:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << PALETTE[img[i][j]];
        cout << '\n';
    }
    cout << "Поточні розміри: " << rows << " x " << cols << '\n';
}

void showStats(int **img, int rows, int cols) {
    int minR, minC, maxR, maxC;
    findExtremes(img, rows, cols, minR, minC, maxR, maxC);
    cout << "Найтемніший піксель: " << img[minR][minC]
         << " (рядок " << minR + 1 << ", стовпець " << minC + 1 << ")\n";
    cout << "Найсвітліший піксель: " << img[maxR][maxC]
         << " (рядок " << maxR + 1 << ", стовпець " << maxC + 1 << ")\n";

    int total = 0;
    int *rowSums = new int[rows];
    for (int i = 0; i < rows; i++) {
        int *row = img[i];
        int sum = 0;
        for (int j = 0; j < cols; j++)
            sum += *(row + j);
        rowSums[i] = sum;
        total += sum;
    }
    cout << fixed << setprecision(2);
    cout << "Середня яскравість: " << (double)total / (rows * cols) << '\n';
    cout << setprecision(1) << "Середня по рядках:";
    for (int i = 0; i < rows; i++)
        cout << ' ' << (double)rowSums[i] / cols;
    cout << '\n';
    cout.unsetf(ios::fixed);
    delete[] rowSums;
    rowSums = nullptr;
}

void invertImage(int **img, int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            img[i][j] = 9 - img[i][j];
    cout << "Яскравість інвертовано.\n";
    printTable(img, rows, cols);
}

void mirrorImage(int **img, int rows, int cols) {
    cout << "Зображення віддзеркалено.\nПочаткове:\n";
    printTable(img, rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols / 2; j++)
            swapPixels(&img[i][j], &img[i][cols - 1 - j]);
    cout << "Результат:\n";
    printTable(img, rows, cols);
}

void rotateAndShow(int **&img, int &rows, int &cols) {
    img = rotateRight(img, rows, cols);
    int t = rows; rows = cols; cols = t;
    cout << "Зображення повернуто.\nНові розміри: " << rows << " x " << cols << '\n';
    printTable(img, rows, cols);
}

int main() {
    int rows, cols;

    cout << "Висота зображення: ";
    if (!readInt(rows)) { cout << "Помилка: потрібно ввести ціле число.\n"; return 1; }
    if (rows < 1 || rows > MAX_SIZE) { cout << "Помилка: висота має бути від 1 до 20.\n"; return 1; }

    cout << "Ширина зображення: ";
    if (!readInt(cols)) { cout << "Помилка: потрібно ввести ціле число.\n"; return 1; }
    if (cols < 1 || cols > MAX_SIZE) { cout << "Помилка: ширина має бути від 1 до 20.\n"; return 1; }

    int **img = allocImage(rows, cols);

    cout << "Яскравість пікселів (0..9):\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int v;
            if (!readInt(v)) {
                cout << "Помилка: потрібно ввести ціле число.\n";
                freeImage(img, rows);
                return 1;
            }
            if (v < 0 || v > 9) {
                cout << "Помилка: яскравість має бути від 0 до 9.\n";
                freeImage(img, rows);
                return 1;
            }
            img[i][j] = v;
        }
    }

    int choice;
    do {
        cout << "\n===== Меню =====\n"
                "1 - Показати зображення\n"
                "2 - Статистика яскравості\n"
                "3 - Інвертувати яскравість\n"
                "4 - Віддзеркалити по горизонталі\n"
                "5 - Повернути на 90 градусів праворуч\n"
                "0 - Вийти\n"
                "Ваш вибір: ";
        if (!readInt(choice)) {
            if (cin.eof()) { choice = 0; }
            else { cout << "Помилка: потрібно ввести число від 0 до 5.\n"; choice = -1; continue; }
        }
        switch (choice) {
            case 1: showImage(img, rows, cols); break;
            case 2: showStats(img, rows, cols); break;
            case 3: invertImage(img, rows, cols); break;
            case 4: mirrorImage(img, rows, cols); break;
            case 5: rotateAndShow(img, rows, cols); break;
            case 0: cout << "Вихід.\n"; break;
            default: cout << "Помилка: невідомий пункт меню.\n";
        }
    } while (choice != 0);

    freeImage(img, rows);
    return 0;
}