#include <iostream>
#include <iomanip>
using namespace std;

// Ініціалізація констант
const int MIN_SIZE = 1;
const int MAX_SIZE = 20;
const int MAX_BRIGHTNESS = 9;
const char PALETTE[] = " .:-=+*#%@";

// Відкидання залишку поточного рядка вводу.
void skipLine() {
    char ch;
    while (cin.get(ch) && ch != '\n') {}
}

// Перевірка, чи рядок закінчився
bool restOfLineIsEmpty() {
    bool empty = true;
    char ch;
    while (cin.get(ch) && ch != '\n') {
        if (ch != ' ' && ch != '\t' && ch != '\r')
            empty = false;
    }
    return empty;
}

// Зчитування одного цілого числа в заданих межах
bool readIntInRange(const char *prompt, const char *errorMsg, int low, int high, int &value) {
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() && cin.eof())
            return false;

        bool ok = !cin.fail() && value >= low && value <= high;
        cin.clear();
        bool lineClean = restOfLineIsEmpty();
        if (ok && lineClean)
            return true;

        cout << errorMsg << endl;
    }
}

// Виділення двовимірного масиву
int **allocImage(int rows, int cols) {
    int **img = new int *[rows];
    for (int i = 0; i < rows; i++)
        img[i] = new int[cols]();
    return img;
}

// Звільнення пам'яті
void freeImage(int **&img, int rows) {
    if (img == nullptr)
        return;

    for (int i = 0; i < rows; i++) {
        delete[] img[i];
        img[i] = nullptr;
    }
    delete[] img;
    img = nullptr;
}

// Зчитування введених даних
bool readImage(int **&img, int &rows, int &cols) {
    if (!readIntInRange("Висота зображення: ",
                        "Помилка: висота має бути цілим числом від 1 до 20. Спробуйте ще раз.",
                        MIN_SIZE, MAX_SIZE, rows))
        return false;

    if (!readIntInRange("Ширина зображення: ",
                        "Помилка: ширина має бути цілим числом від 1 до 20. Спробуйте ще раз.",
                        MIN_SIZE, MAX_SIZE, cols))
        return false;

    img = allocImage(rows, cols);

    cout << "Яскравість пікселів (0..9):" << endl;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int value = 0;
            while (true) {
                cin >> value;

                if (cin.fail() && cin.eof()) {
                    freeImage(img, rows);
                    return false;
                }

                bool ok = !cin.fail() && value >= 0 && value <= MAX_BRIGHTNESS;
                if (ok) {
                    // після числа має бути пробіл, кінець рядка чи кінець вводу
                    int next = cin.peek();
                    if (next != istream::traits_type::eof() && next != ' ' &&
                        next != '\t' && next != '\r' && next != '\n')
                        ok = false;
                }

                if (ok) {
                    img[i][j] = value;
                    break;
                }

                cin.clear();
                skipLine();
                cout << "Помилка: піксель (рядок " << i + 1 << ", стовпець "
                     << j + 1 << ") має бути цілим числом від 0 до 9. "
                     << "Введіть пікселі ще раз, починаючи з цього." << endl;
            }
        }
    }
    skipLine();
    return true;
}

// Виведення таблиці чисел
void printMatrix(int **img, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (j > 0)
                cout << ' ';
            cout << img[i][j];
        }
        cout << endl;
    }
}

// Виведення таблиці символів
void printArt(int **img, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << PALETTE[img[i][j]];
        cout << endl;
    }
}

// 1. Показати зображення
void showImage(int **img, int rows, int cols) {
    cout << "Зображення " << rows << " x " << cols << ":" << endl;
    printMatrix(img, rows, cols);
    cout << "Малюнок:" << endl;
    printArt(img, rows, cols);
}

// Знаходження мінімального і максимального значення
void findExtremes(int **img, int rows, int cols,
                  int &minRow, int &minCol, int &maxRow, int &maxCol) {
    int *first = img[0];
    int minValue = *first;
    int maxValue = *first;
    minRow = minCol = maxRow = maxCol = 0;

    for (int i = 0; i < rows; i++) {
        int *row = img[i];
        for (int j = 0; j < cols; j++) {
            int value = *(row + j);
            if (value < minValue) {
                minValue = value;
                minRow = i;
                minCol = j;
            }
            if (value > maxValue) {
                maxValue = value;
                maxRow = i;
                maxCol = j;
            }
        }
    }
}

// 2. Статистика яскравості
void showStats(int **img, int rows, int cols) {
    int minRow, minCol, maxRow, maxCol;
    findExtremes(img, rows, cols, minRow, minCol, maxRow, maxCol);

    int *minRowPtr = img[minRow];
    int *maxRowPtr = img[maxRow];

    cout << "Найтемніший піксель: " << *(minRowPtr + minCol)
         << " (рядок " << minRow + 1 << ", стовпець " << minCol + 1 << ")" << endl;
    cout << "Найсвітліший піксель: " << *(maxRowPtr + maxCol)
         << " (рядок " << maxRow + 1 << ", стовпець " << maxCol + 1 << ")" << endl;

    // Суми по рядках та загальна сума (обхід через вказівник на рядок).
    int totalSum = 0;
    double *rowAverages = new double[rows];
    for (int i = 0; i < rows; i++) {
        int *row = img[i];
        int rowSum = 0;
        for (int j = 0; j < cols; j++)
            rowSum += *(row + j);
        totalSum += rowSum;
        rowAverages[i] = (double)rowSum / cols;
    }

    cout << fixed << setprecision(2);
    cout << "Середня яскравість: " << (double)totalSum / (rows * cols) << endl;

    cout << setprecision(1);
    cout << "Середня по рядках:";
    for (int i = 0; i < rows; i++)
        cout << ' ' << rowAverages[i];
    cout << endl;

    delete[] rowAverages;
    rowAverages = nullptr;
}

// 3. Інвертувати яскравість
void invertImage(int **img, int rows, int cols) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            img[i][j] = MAX_BRIGHTNESS - img[i][j];

    cout << "Яскравість інвертовано." << endl;
    printMatrix(img, rows, cols);
}

// Обмін двох пікселів
void swapPixels(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 4. Віддзеркалити по горизонталі
void mirrorImage(int **img, int rows, int cols) {
    cout << "Зображення віддзеркалено." << endl;
    cout << "Початкове:" << endl;
    printMatrix(img, rows, cols);

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols / 2; j++)
            swapPixels(&img[i][j], &img[i][cols - 1 - j]);

    cout << "Результат:" << endl;
    printMatrix(img, rows, cols);
}

// 5. Повернути на 90 градусів праворуч
int **rotateRight(int **img, int rows, int cols) {
    int **rotated = allocImage(cols, rows);

    // Перший рядок початкового стає останнім стовпцем нового.
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            rotated[j][rows - 1 - i] = img[i][j];

    freeImage(img, rows);
    return rotated;
}

// Вивід результату повороту (розміри вже оновлені).
void showRotated(int **img, int rows, int cols) {
    cout << "Зображення повернуто." << endl;
    cout << "Нові розміри: " << rows << " x " << cols << endl;
    printMatrix(img, rows, cols);
}

// Виведення меню
void printMenu() {
    cout << endl << "========================== Меню ==========================" << endl;
    cout << "1. Показати зображення" << endl;
    cout << "2. Статистика яскравості" << endl;
    cout << "3. Інвертувати яскравість" << endl;
    cout << "4. Віддзеркалити по горизонталі" << endl;
    cout << "5. Повернути на 90 градусів праворуч" << endl;
    cout << "0. Вийти" << endl;
}

int main() {
    cout << endl << "============ Редактор монохромного зображення ============" << endl;
    int **img = nullptr;
    int rows = 0;
    int cols = 0;

    if (!readImage(img, rows, cols)) {
        cout << endl
             << "Ввід завершено завчасно. Роботу програми припинено." << endl;
        return 1;
    }

    int choice = 0;
    do {
        printMenu();

        if (!readIntInRange("Ваш вибір: ",
                            "Помилка: такого пункту меню немає. Введіть число від 0 до 5.",
                            0, 5, choice))
        {
            cout << endl
                 << "Ввід завершено. Вихід з програми." << endl;
            choice = 0;
        }
        else {
            cout << endl;
            switch (choice) {
                case 1:
                    showImage(img, rows, cols);
                    break;
                case 2:
                    showStats(img, rows, cols);
                    break;
                case 3:
                    invertImage(img, rows, cols);
                    break;
                case 4:
                    mirrorImage(img, rows, cols);
                    break;
                case 5:
                {
                    img = rotateRight(img, rows, cols);
                    int temp = rows; // висота і ширина міняються місцями
                    rows = cols;
                    cols = temp;
                    showRotated(img, rows, cols);
                    break;
                }
                default:
                    break;
            }
        }
    } while (choice != 0);

    freeImage(img, rows);
    return 0;
}