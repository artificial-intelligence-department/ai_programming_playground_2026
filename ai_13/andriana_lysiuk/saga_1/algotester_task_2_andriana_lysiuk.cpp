#include <iostream>

using namespace std;

//вимога 16: своя структура даних для зберігання номера компанії та довжини її офісу
struct Company {
    int id;
    int length;
};

void quickSort(Company* arr, int left, int right) {
    int i = left, j = right;
    int pivot = arr[(left + right) / 2].length;

    while (i <= j) {
        while (arr[i].length < pivot) i++;
        while (arr[j].length > pivot) j--;
        if (i <= j) {
            Company temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }

    if (left < j) quickSort(arr, left, j);
    if (i < right) quickSort(arr, i, right);
}

//вимога 13: параметри функції (вказівник на масив структур та кількість елементів)
//вимога 17: використання вказівника для доступу до полів елементів масиву структур
void printOrder(const Company* companies, int n) {
    for (int i = 0; i < n; i++) {
        cout << (companies + i)->id << (i + 1 < n ? " " : "");
    }
    cout << endl;
}

int main() {
    int n;
    cin >> n;

    Company companies[100005];
    for (int i = 0; i < n; i++) {
        companies[i].id = i + 1;
        cin >> companies[i].length;
    }

    quickSort(companies, 0, n - 1);

    printOrder(companies, n);

    return 0;
}