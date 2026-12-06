/*Задача Офісна Вулиця. Частина 1 (Algotester)(Контест)
Виконав: Сукач Андрій
Група: СШІ-14*/
#include <iostream>

using namespace std;

// 16. в коді використано свою структуру даних для збереження початкового номера компанії та довжини її офісу
struct Office {
    int id;
    int length;
};

void quickSort(Office *l, int left, int right);

Office l[100200];

int main(){
    int n;
    cin >> n;

    for (int i = 0; i < n; i++){
        l[i].id = i + 1;
        cin >> l[i].length;
    }
        quickSort(l, 0, n-1);

     for (int i = 0; i < n; i++){
        cout << l[i].id << " ";
    }
}

void quickSort(Office *l, int left, int right) {
    int i = left, j = right;
    Office centre = l[(left + right) / 2];

    while (i <= j) {
        while (l[i].length < centre.length) i++;
        while (l[j].length > centre.length) j--;
        if (i <= j) {
            Office temp = l[i];
            l[i] = l[j];
            l[j] = temp;
            i++;
            j--;
        }
    }
    if (left < j) quickSort(l, left, j);
    if (i < right) quickSort(l, i, right);
}

