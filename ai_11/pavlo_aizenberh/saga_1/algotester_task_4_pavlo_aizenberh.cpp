//Зростаюча таблиця
#include <iostream>
using namespace std;

// Вимоги 12, 13, 17: рекурсивне сортування масиву
void quickSort(int* arr, int left, int right) {
    if (left >= right)
        return;

    int i = left;
    int j = right;
    int pivot = arr[left + (right - left) / 2];

    while (i <= j) {
        while (arr[i] < pivot)
            i++;

        while (arr[j] > pivot)
            j--;

        if (i <= j) {
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;

            i++;
            j--;
        }
    }

    if (left < j)
        quickSort(arr, left, j);

    if (i < right)
        quickSort(arr, i, right);
}

// Вимога 13: функція для заповнення таблиці діагоналями
void fillMatrix(int** matrix, int* arr, int n, int m,
                bool reverse) {
    int k = 0;

    for (int d = 0; d < n + m - 1; d++) {
        int start = d - m + 1;

        if (start < 0)
            start = 0;

        int end = d;

        if (end >= n)
            end = n - 1;

        // Вимога 5: вибір напрямку заповнення
        if (!reverse) {
            for (int i = start; i <= end; i++) {
                matrix[i][d - i] = arr[k++];
            }
        }
        else {
            for (int i = end; i >= start; i--) {
                matrix[i][d - i] = arr[k++];
            }
        }
    }
}

// Вимога 13: функція перевірки таблиці
bool checkMatrix(int** matrix, int n, int m) {
    // Вимога 10: вкладені цикли for
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {

            if (i > 0 && matrix[i][j] <= matrix[i - 1][j])
                return false;

            if (j > 0 && matrix[i][j] <= matrix[i][j - 1])
                return false;
        }
    }

    return true;
}

int main() {
    int t;

    // Вимога 15: введення кількості тестів
    cin >> t;

    // Вимога 9: цикл while для опрацювання тестів
    while (t--) {
        int n, m;
        cin >> n >> m;

        // Вимоги 6, 17: динамічний одновимірний масив
        int* arr = new int[n * m];

        // Вимоги 7, 17: динамічна двовимірна таблиця
        int** matrix = new int*[n];

        for (int i = 0; i < n; i++) {
            matrix[i] = new int[m];
        }

        for (int i = 0; i < n * m; i++) {
            cin >> arr[i];
        }

        quickSort(arr, 0, n * m - 1);

        fillMatrix(matrix, arr, n, m, false);

        bool correct = checkMatrix(matrix, n, m);

        if (!correct) {
            fillMatrix(matrix, arr, n, m, true);
            correct = checkMatrix(matrix, n, m);
        }

        // Вимоги 5, 15: розгалуження та виведення
        if (correct) {
            cout << "YES" << endl;

            for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    cout << matrix[i][j] << " ";
                }
                cout << endl;
            }
        }
        else {
            cout << "NO" << endl;
        }

        for (int i = 0; i < n; i++) {
            delete[] matrix[i];
        }

        delete[] matrix;
        delete[] arr;
    }

    return 0;
}