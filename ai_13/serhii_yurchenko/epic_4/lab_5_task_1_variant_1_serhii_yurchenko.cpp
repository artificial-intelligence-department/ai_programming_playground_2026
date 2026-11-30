#include <cctype>
#include <cstddef>
#include <iostream>
#include <new>

using namespace std;

char* readDigits() {
    cin >> ws;
    size_t capacity = 32;
    size_t length = 0;
    char* row = new (nothrow) char[capacity];
    if (!row) return nullptr;
    int symbol = cin.peek();
    while (symbol != char_traits<char>::eof() && !isspace(symbol)) {
        if (symbol < '0' || symbol > '9') {
            delete[] row;
            return nullptr;
        }
        if (length + 1 == capacity) {
            if (capacity > static_cast<size_t>(-1) / 2) {
                delete[] row;
                return nullptr;
            }
            capacity *= 2;
            char* expanded = new (nothrow) char[capacity];
            if (!expanded) {
                delete[] row;
                return nullptr;
            }
            for (size_t i = 0; i < length; ++i) {
                expanded[i] = row[i];
            }
            delete[] row;
            row = expanded;
        }
        row[length++] = static_cast<char>(cin.get());
        symbol = cin.peek();
    }
    if (length == 0 || row[length - 1] != '0') {
        delete[] row;
        return nullptr;
    }
    row[length] = '\0';
    return row;
}

size_t extractWord(const char* row, size_t& position) {
    const size_t start = position;
    while (row[position] != '0') {
        ++position;
    }
    const size_t length = position - start;
    ++position;
    return length;
}

bool printGroup(const char* row, int& column) {
    const int lineWidth = 60;
    size_t length = 0;
    while (row[length] != '\0') {
        ++length;
    }
    char* group = new (nothrow) char[length + 2];
    if (!group) return false;
    size_t written = 0;
    group[written++] = '(';

    for (size_t position = 0; row[position] != '\0';) {
        const size_t start = position;
        const size_t wordLength = extractWord(row, position);
        if (wordLength == 0) continue;
        if (written > 1) group[written++] = ',';
        for (size_t i = 0; i < wordLength; ++i) {
            group[written++] = row[start + i];
        }
    }
    group[written++] = ')';

    if (column != 0 && written > static_cast<size_t>(lineWidth - column)) {
        cout << '\n';
        column = 0;
    }
    for (size_t i = 0; i < written; ++i) {
        if (column == lineWidth) {
            cout << '\n';
            column = 0;
        }
        cout << group[i];
        ++column;
    }
    delete[] group;
    return true;
}

void freeMatrix(char** matrix, int rows) {
    for (int i = 0; i < rows; ++i) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

int main() {
    int rows;
    if (!(cin >> rows) || rows < 1) {
        cerr << "Введіть кількість рядків.\n";
        return 1;
    }

    char** matrix = new (nothrow) char*[rows];
    if (!matrix) return 1;
    for (int i = 0; i < rows; ++i) {
        matrix[i] = readDigits();
        if (matrix[i] == nullptr) {
            cerr << "Кожен рядок має містити цифри та завершуватися нулем.\n";
            freeMatrix(matrix, i);
            return 1;
        }
    }

    int column = 0;
    for (int i = 0; i < rows; ++i) {
        if (!printGroup(matrix[i], column)) {
            freeMatrix(matrix, rows);
            return 1;
        }
    }
    freeMatrix(matrix, rows);
    cout << '\n';
}
