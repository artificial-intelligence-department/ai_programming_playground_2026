#include <cctype>
#include <iostream>
#include <new>

using namespace std;

void freeImage(int**& img, int rows) {
    if (img == nullptr) return;
    for (int i = 0; i < rows; ++i) {
        delete[] img[i];
        img[i] = nullptr;
    }
    delete[] img;
    img = nullptr;
}

int** allocateImage(int rows, int cols) {
    int** img = new int*[rows]{};
    try {
        for (int i = 0; i < rows; ++i) img[i] = new int[cols];
    } catch (const bad_alloc&) {
        freeImage(img, rows);
        throw;
    }
    return img;
}

void showImage(int** img, int rows, int cols) {
    const char palette[] = " .:-=+*#%@";
    cout << "Пікселі:\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (j > 0) cout << ' ';
            cout << img[i][j];
        }
        cout << '\n';
    }
    cout << "Малюнок:\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) cout << palette[img[i][j]];
        cout << '\n';
    }
    cout << "Розміри: " << rows << " x " << cols << '\n';
}

void findExtremes(int** img, int rows, int cols,
                  int& minRow, int& minCol, int& maxRow, int& maxCol) {
    minRow = minCol = maxRow = maxCol = 0;
    int minimum = **img;
    int maximum = **img;
    for (int i = 0; i < rows; ++i) {
        int* row = img[i];
        for (int j = 0; j < cols; ++j) {
            const int pixel = *(row + j);
            if (pixel < minimum) {
                minimum = pixel;
                minRow = i;
                minCol = j;
            }
            if (pixel > maximum) {
                maximum = pixel;
                maxRow = i;
                maxCol = j;
            }
        }
    }
}

void printStatistics(int** img, int rows, int cols) {
    int minRow, minCol, maxRow, maxCol;
    findExtremes(img, rows, cols, minRow, minCol, maxRow, maxCol);
    cout << "Найтемніший піксель: " << *(img[minRow] + minCol)
              << " (рядок " << minRow + 1 << ", стовпець " << minCol + 1 << ")\n"
              << "Найсвітліший піксель: " << *(img[maxRow] + maxCol)
              << " (рядок " << maxRow + 1 << ", стовпець " << maxCol + 1 << ")\n";

    int total = 0;
    cout.setf(ios::fixed, ios::floatfield);
    cout.precision(2);
    cout << "Середні по рядках:";
    for (int i = 0; i < rows; ++i) {
        int* row = img[i];
        int sum = 0;
        for (int j = 0; j < cols; ++j) sum += *(row + j);
        total += sum;
        cout << ' ' << static_cast<double>(sum) / cols;
    }
    cout << "\nСередня яскравість: " << static_cast<double>(total) / (rows * cols)
              << '\n';
}

void invertImage(int** img, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) img[i][j] = 9 - img[i][j];
    }
}

void swapPixels(int* a, int* b) {
    const int temp = *a;
    *a = *b;
    *b = temp;
}

void mirrorImage(int** img, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols / 2; ++j) {
            swapPixels(&img[i][j], &img[i][cols - 1 - j]);
        }
    }
}

int** rotateRight(int** img, int rows, int cols) {
    int** rotated = allocateImage(cols, rows);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) rotated[j][rows - 1 - i] = img[i][j];
    }
    freeImage(img, rows);
    return rotated;
}

bool readBounded(int& value, int minimum, int maximum) {
    cin >> ws;
    int symbol = cin.peek();
    const bool negative = symbol == '-';
    if (symbol == '+' || symbol == '-') {
        cin.get();
        symbol = cin.peek();
    }

    const long long limit = negative ? -static_cast<long long>(minimum) : maximum;
    long long number = 0;
    bool hasDigit = false;
    bool valid = true;
    while (symbol != char_traits<char>::eof() && !isspace(symbol)) {
        if (symbol >= '0' && symbol <= '9') {
            hasDigit = true;
            if (valid) {
                number = number * 10 + (symbol - '0');
                valid = number <= limit;
            }
        } else {
            valid = false;
        }
        cin.get();
        symbol = cin.peek();
    }
    if (!hasDigit || !valid) return false;
    const long long signedNumber = negative ? -number : number;
    if (signedNumber < minimum || signedNumber > maximum) return false;
    value = static_cast<int>(signedNumber);
    return true;
}

bool readPixels(int** img, int rows, int cols) {
    cout << "Введіть пікселі (0..9):\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (!readBounded(img[i][j], 0, 9)) return false;
        }
    }
    return true;
}

int main() {
    int rows, cols;
    cout << "Введіть висоту й ширину (1..20): ";
    if (!readBounded(rows, 1, 20) || !readBounded(cols, 1, 20)) {
        cout << "Помилка: недопустимі розміри.\n";
        return 1;
    }

    int** img = nullptr;
    try {
        img = allocateImage(rows, cols);
        if (!readPixels(img, rows, cols)) {
            cout << "Помилка: недопустима яскравість.\n";
            freeImage(img, rows);
            return 1;
        }

        int option = -1;
        do {
            cout << "\n1 — показати, 2 — статистика, 3 — інверсія,\n"
                      << "4 — віддзеркалення, 5 — поворот, 0 — вихід\nВаш вибір: ";
            if (!readBounded(option, 0, 5)) {
                if (!cin) break;
                option = -1;
                cout << "Невідомий пункт меню.\n";
                continue;
            }
            switch (option) {
                case 1: showImage(img, rows, cols); break;
                case 2: printStatistics(img, rows, cols); break;
                case 3:
                    invertImage(img, rows, cols);
                    cout << "Яскравість інвертовано.\n";
                    break;
                case 4:
                    mirrorImage(img, rows, cols);
                    cout << "Зображення віддзеркалено.\n";
                    break;
                case 5: {
                    img = rotateRight(img, rows, cols);
                    const int oldRows = rows;
                    rows = cols;
                    cols = oldRows;
                    cout << "Нові розміри: " << rows << " x " << cols << '\n';
                    break;
                }
                case 0: break;
            }
        } while (option != 0);
    } catch (const bad_alloc&) {
        cout << "Помилка: недостатньо пам’яті.\n";
        freeImage(img, rows);
        return 1;
    }
    freeImage(img, rows);
}
