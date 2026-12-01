
// Лабораторна робота № 4, варіант 16
// Онишко Даніель, ШІ-14

#include <iostream>

using namespace std;

const int MAX_SIZE = 100;   // фізична довжина масиву

// Друк черги від голови до хвоста
void printQueue(const int queue[], int length) {
    if (length == 0) {
        cout << "Черга порожня\n";
        return;
    }
    cout << "Черга (" << length << " ел.): голова -> ";
    for (int i = 0; i < length; i++)
        cout << queue[i] << ' ';
    cout << "<- хвіст\n";
}

// Додавання елемента в кінець черги
bool enqueue(int queue[], int& length, int value) {
    if (length == MAX_SIZE)
        return false;           // якшо місця нема
    queue[length] = value;
    length++;
    return true;
}

// Знищення першого елемента все інше зсувається на одну позицію вліво
bool dequeue(int queue[], int& length, int& removed) {
    if (length == 0)
        return false;           // нічого знищувати
    removed = queue[0];
    for (int i = 1; i < length; i++)
        queue[i - 1] = queue[i];
    length--;
    return true;
}

// Зчитування цілого числа з повтором запиту якшо є помилка
int readInt(const char* prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Потрібне ціле число, спробуйте ще раз: ";
    }
    return value;
}

int main() {
    int queue[MAX_SIZE];
    int length = 0;             // реальна довжина черги

    int start = readInt("Скільки елементів додати на початку (0..100)? ");
    while (start < 0 || start > MAX_SIZE)
        start = readInt("Кількість має бути від 0 до 100: ");

    for (int i = 0; i < start; i++) {
        cout << "Елемент " << i + 1 << ": ";
        enqueue(queue, length, readInt(""));
    }
    printQueue(queue, length);

    int choice;
    do {
        cout << "\n1 - додати елемент\n"
             << "2 - знищити елемент\n"
             << "0 - вихід\n";
        choice = readInt("Ваш вибір: ");

        if (choice == 1) {
            int value = readInt("Значення нового елемента: ");
            if (enqueue(queue, length, value))
                cout << "Додано " << value << " у кінець черги\n";
            else
                cout << "Черга переповнена, додати неможливо\n";
            printQueue(queue, length);
        }
        else if (choice == 2) {
            int removed;
            if (dequeue(queue, length, removed))
                cout << "Знищено перший елемент: " << removed << '\n';
            else
                cout << "Черга порожня, знищувати нічого\n";
            printQueue(queue, length);
        }
        else if (choice != 0) {
            cout << "Немає такого пункту\n";
        }
    } while (choice != 0);

    cout << "Роботу завершено\n";
    return 0;
}
