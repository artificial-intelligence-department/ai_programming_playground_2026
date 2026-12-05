/*
    Algotester Lab 4_1v1, Момоток Артем, ШІ-13
*/
#include <iostream>
#include <algorithm>

using namespace std;

// Виводить масив у форматі: спочатку кількість елементів, потім самі елементи
void printArr(int arr[], int k) {
    cout << k << "\n";
    for (int i = 0; i < k; i++) {
        if (i > 0) cout << " ";
        cout << arr[i];
    }
    cout << "\n";
}

int main() {
    // Масиви з вхідними даними та результуючий масив для операцій над множинами
    int A[100], B[100];
    int R[200];
    int N, M;

    // Перша множина
    cin >> N;
    for (int i = 0; i < N; i++) cin >> A[i];

    // Друга множина
    cin >> M;
    for (int i = 0; i < M; i++) cin >> B[i];

    // Сортування
    sort(A, A + N);
    sort(B, B + M);

    int* end;

    // Різниця A \ B
    end = set_difference(A, A + N, B, B + M, R);
    printArr(R, end - R);

    // Різниця B \ A
    end = set_difference(B, B + M, A, A + N, R);
    printArr(R, end - R);

    // Перетин множин A ∩ B
    end = set_intersection(A, A + N, B, B + M, R);
    printArr(R, end - R);

    // Об'єднання множин A ∪ B
    end = set_union(A, A + N, B, B + M, R);
    printArr(R, end - R);

    // Симетрична різниця A Δ B
    end = set_symmetric_difference(A, A + N, B, B + M, R);
    printArr(R, end - R);

    return 0;
}   