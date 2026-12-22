/*
Назва: Class Pratice Work
Автор: Макух Арсеній
Група: ШІ-13
*/

#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

bool readInteger(int &value, int low, int high) {
    string strOfNums;
    if (!(cin >> strOfNums) || strOfNums.empty()) return false;

    int number = 0;
    
    for (char ch : strOfNums) {
        if (ch < '0' || ch > '9') return false;
        int digit = ch - '0';
        if (number > (high - digit) / 10) return false;
        number = number * 10 + digit;
    }
    
    if (number < low || number > high) {
        return false;
    }

    value = number;

    return true;
}

int** createImage(int rows, int cols) {
    int** img = new int*[rows];

    for (int i = 0; i < rows; ++i) {
        img[i] = new int[cols];
    }

    return img;
}

void deleteImage(int** &img, int rows) {
    if (img == nullptr) {
        return;
    }

    for (int i = 0; i < rows; ++i) {
        delete[] img[i];
        img[i] = nullptr;
    }
    
    delete[] img;
    img = nullptr;
}

void printNumbers(int** img, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (j > 0) cout << ' ';
            cout << img[i][j];
        }
        cout << '\n';
    }
}

void showImage(int** img, int rows, int cols) {
    const string symbols = " .:-=+*#%@";

    cout << "\nЗображення " << rows << " x " << cols << ":\n";

    printNumbers(img, rows, cols);
    cout << "Малюнок:\n";

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j)
            cout << symbols[img[i][j]];
        cout << '\n';
    }

    cout << "Розміри: " << rows << " x " << cols << "\n";
}

void findExtremes(int **img, int rows, int cols, int &minRow, int &minCol, int &maxRow, int &maxCol) {
    minRow = minCol = maxRow = maxCol = 0;
    int minValue = *img[0], maxValue = *img[0];

    for (int i = 0; i < rows; ++i) {
        int *row = img[i];

        for (int j = 0; j < cols; ++j) {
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

void showStatistics(int** img, int rows, int cols) {
    int minRow, minCol, maxRow, maxCol;

    findExtremes(img, rows, cols, minRow, minCol, maxRow, maxCol);

    cout << "\nНайтемніший піксель: " << *(img[minRow] + minCol) << " (рядок " << minRow + 1
        << ", стовпець " << minCol + 1 << ")\n";

    cout << "Найсвітліший піксель: " << *(img[maxRow] + maxCol) << " (рядок " << maxRow + 1
        << ", стовпець " << maxCol + 1 << ")\n";

    int total = 0;

    cout << fixed << setprecision(1);
    cout << "Середня по рядках: ";
    
    for (int i = 0; i < rows; ++i) {
        int *row = img[i];
        int rowSum = 0;
        for (int j = 0; j < cols; ++j) {
            rowSum += *(row + j);
        }

        total += rowSum;
        
        if (i > 0) {
            cout << ' ';
        }

        cout << static_cast<double>(rowSum) / cols;
    }

    cout << '\n' << setprecision(2) << "Середня яскравість: " << static_cast<double>(total) / (rows * cols) << "\n";
    cout.unsetf(ios::floatfield);
    cout << setprecision(6);
}

void invertImage(int** img, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            img[i][j] = 9 - img[i][j];
        }
    }
    cout << "\nЯскравість інвертовано.\n";

    printNumbers(img, rows, cols);
}

void swapPixels(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void mirrorImage(int** img, int rows, int cols) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols / 2; ++j) {
            swapPixels(&img[i][j], &img[i][cols - 1 - j]);
        }
    }
    cout << "\nЗображення віддзеркалено.\n";

    printNumbers(img, rows, cols);
}

int** rotateRight(int** img, int rows, int cols) {
    int** rotated = createImage(cols, rows);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            rotated[j][rows - 1 - i] = img[i][j];
        }
    }

    deleteImage(img, rows);

    return rotated;
}

void rotateImage(int** &img, int &rows, int &cols) {
    img = rotateRight(img, rows, cols);
    int temp = rows;
    rows = cols;
    cols = temp;

    cout << "\nЗображення повернуто. Нові розміри: " << rows << " x " << cols << "\n";

    printNumbers(img, rows, cols);
}

void printMenu() {
    cout << "\nМеню:\n"
         << "1 - Показати зображення\n"
         << "2 - Статистика яскравості\n"
         << "3 - Інвертувати яскравість\n"
         << "4 - Віддзеркалити по горизонталі\n"
         << "5 - Повернути на 90 градусів праворуч\n"
         << "0 - Вийти\n"
         << "Ваш вибір: ";
}

int main() {
    int rows, cols;

    cout << "Висота зображення (1..20): ";

    if (!readInteger(rows, 1, 20)) {
        cout << "Помилка: некоректна висота.\n";
        return 1;
    }

    cout << "Ширина зображення (1..20): ";
    
    if (!readInteger(cols, 1, 20)) {
        cout << "Помилка: некоректна ширина.\n";
        return 1;
    }

    int** img = createImage(rows, cols);

    cout << "Яскравість пікселів (0..9):\n";

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (!readInteger(img[i][j], 0, 9)) {
                cout << "Помилка: некоректне значення пікселя в рядку "
                     << i + 1 << ", стовпці " << j + 1 << ".\n";

                deleteImage(img, rows);

                return 1;
            }
        }
    }

    int choice = -1;

    do {
        printMenu();
        if (!readInteger(choice, 0, 5)) {
            if (cin.eof()) {
                cout << "\nВвід завершено.\n";
                break;
            }

            cout << "Помилка: введіть ціле число від 0 до 5.\n";

            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: showImage(img, rows, cols); break;
            case 2: showStatistics(img, rows, cols); break;
            case 3: invertImage(img, rows, cols); break;
            case 4: mirrorImage(img, rows, cols); break;
            case 5: rotateImage(img, rows, cols); break;
            case 0: cout << "Завершення програми.\n"; break;
        }
    } while (choice != 0);

    deleteImage(img, rows);

    return 0;
}
