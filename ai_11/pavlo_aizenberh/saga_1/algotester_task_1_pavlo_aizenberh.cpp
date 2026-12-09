//Повторювані числа в матриці
#include <iostream>
using namespace std;

// Вимоги 12, 13, 17: рекурсивна функція
// сортування масиву, переданого через вказівник
void quickSort(int* arr, int left, int right) {
    if (left >= right)
        return;

    int i = left;
    int j = right;
    int pivot = arr[left + (right - left) / 2];

    // Вимога 9: цикл while для поділу масиву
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

    // Вимога 12: рекурсивні виклики функції
    if (left < j)
        quickSort(arr, left, j);

    if (i < right)
        quickSort(arr, i, right);
}

// Вимога 7: двовимірний масив для збереження матриці
int matrix[1000][1000];

int main() {
    // Вимога 1: цілочисельні змінні
    int n, m;

    // Вимога 15: введення даних
    cin >> n >> m;

    // Вимоги 6, 17: динамічні одновимірні масиви
    int* arr = new int[n * m];
    int* result = new int[n * m];

    int index = 0;

    // Вимога 10: вкладені цикли for для обходу матриці
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> matrix[i][j];
            arr[index] = matrix[i][j];
            index++;
        }
    }

    quickSort(arr, 0, n * m - 1);

    int count = 0;

    // Вимога 5: перевірка сусідніх елементів
    for (int i = 0; i < n * m - 1; i++) {
        if (arr[i] == arr[i + 1]) {
            result[count] = arr[i];
            count++;
            i++;
        }
    }

    // Вимога 15: виведення результатів
    cout << count << endl;

    for (int i = 0; i < count; i++) {
        cout << result[i] << " ";
    }

    delete[] arr;
    delete[] result;

    return 0;
}