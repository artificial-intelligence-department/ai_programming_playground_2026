// Лабораторна робота №10, варіант 4
// однонаправлений список з ключовим полем int:
// знищити елемент із заданим номером, додати K елементів, починаючи із заданого номера

#include <stdio.h>

// вузол списку: ключ і адреса наступного вузла
struct Point {
    int key;
    Point *next;
};

// зчитую ціле число, при помилці вводу повертаю false
bool readInt(const char *prompt, int &value) {
    printf("%s", prompt);
    if (scanf("%d", &value) != 1) {
        return false;
    }
    return true;
}

// додаю вузол у кінець, tail - адреса останнього вузла (щоб не йти щоразу від голови)
void pushBack(Point *&first, Point *&tail, int key) {
    Point *p = new Point;
    p->key = key;
    p->next = NULL;
    if (first == NULL) {
        first = p;
    } else {
        tail->next = p;
    }
    tail = p;
}

// 1. створення списку з n елементів, ключі вводить користувач
// повертаю вказівник на перший елемент (NULL, якщо ввід некоректний)
Point *makeList(int n, bool &ok) {
    Point *first = NULL;
    Point *tail = NULL;
    ok = true;
    printf("Введіть ключі (%d шт.) через пробіл: ", n);
    for (int i = 0; i < n; i++) {
        int key;
        if (scanf("%d", &key) != 1) {
            ok = false;
            break;
        }
        pushBack(first, tail, key);
    }
    return first;
}

// кількість елементів списку
int listSize(Point *first) {
    int size = 0;
    for (Point *p = first; p != NULL; p = p->next) {
        size++;
    }
    return size;
}

// 4. друк списку, якщо він порожній - повідомлення
void printList(Point *first) {
    if (first == NULL) {
        printf("Список порожній\n");
        return;
    }
    printf("Список (%d ел.):", listSize(first));
    for (Point *p = first; p != NULL; p = p->next) {
        printf(" %d", p->key);
    }
    printf("\n");
}

// 3. знищення елемента з номером number (нумерація з 1)
// повертаю false, якщо такого номера немає
bool deleteAt(Point *&first, int number) {
    if (first == NULL || number < 1) {
        return false;
    }
    if (number == 1) {
        // видаляю голову: перший стає другим
        Point *del = first;
        first = first->next;
        delete del;
        return true;
    }
    // шукаю попередній вузол (номер number - 1)
    Point *prev = first;
    for (int i = 1; i < number - 1 && prev != NULL; i++) {
        prev = prev->next;
    }
    if (prev == NULL || prev->next == NULL) {
        return false;
    }
    Point *del = prev->next;
    prev->next = del->next;
    delete del;
    return true;
}

// 2. додавання k елементів так, щоб перший новий мав номер number
// допустимі номери від 1 до size + 1 (size + 1 - додати в кінець)
bool insertK(Point *&first, int number, int k, int keys[]) {
    int size = listSize(first);
    if (number < 1 || number > size + 1 || k < 1) {
        return false;
    }
    // будую окремий ланцюжок з k нових вузлів
    Point *chainFirst = NULL;
    Point *chainTail = NULL;
    for (int i = 0; i < k; i++) {
        pushBack(chainFirst, chainTail, keys[i]);
    }
    if (number == 1) {
        // ланцюжок стає на початок
        chainTail->next = first;
        first = chainFirst;
        return true;
    }
    // вузол з номером number - 1, після нього вставляю ланцюжок
    Point *prev = first;
    for (int i = 1; i < number - 1; i++) {
        prev = prev->next;
    }
    chainTail->next = prev->next;
    prev->next = chainFirst;
    return true;
}

// 5. знищення списку: звільняю всі вузли по черзі
void deleteList(Point *&first) {
    while (first != NULL) {
        Point *del = first;
        first = first->next;
        delete del;
    }
}

int main() {
    int n;
    if (!readInt("Кількість елементів списку: ", n) || n < 0) {
        printf("Помилка: кількість має бути невід'ємним цілим числом.\n");
        return 1;
    }
    bool ok;
    Point *first = makeList(n, ok);
    if (!ok) {
        printf("Помилка: ключ має бути цілим числом.\n");
        deleteList(first);
        return 1;
    }
    printf("Сформовано список.\n");
    printList(first);

    // знищення елемента із заданим номером
    int number;
    if (!readInt("Номер елемента для знищення: ", number)) {
        printf("Помилка: номер має бути цілим числом.\n");
        deleteList(first);
        return 1;
    }
    if (deleteAt(first, number)) {
        printf("Елемент №%d знищено.\n", number);
    } else {
        printf("Елемента з номером %d немає, список не змінено.\n", number);
    }
    printList(first);

    // додавання k елементів, починаючи із заданого номера
    int k, pos;
    if (!readInt("Скільки елементів додати (K): ", k) || k < 1) {
        printf("Помилка: K має бути натуральним числом.\n");
        deleteList(first);
        return 1;
    }
    if (!readInt("З якого номера додати: ", pos)) {
        printf("Помилка: номер має бути цілим числом.\n");
        deleteList(first);
        return 1;
    }
    int *keys = new int[k];
    printf("Введіть нові ключі (%d шт.): ", k);
    for (int i = 0; i < k; i++) {
        if (scanf("%d", &keys[i]) != 1) {
            printf("Помилка: ключ має бути цілим числом.\n");
            delete[] keys;
            deleteList(first);
            return 1;
        }
    }
    if (insertK(first, pos, k, keys)) {
        printf("Додано %d ел., починаючи з номера %d.\n", k, pos);
    } else {
        printf("Номер %d недопустимий (можна від 1 до %d), список не змінено.\n",
               pos, listSize(first) + 1);
    }
    delete[] keys;
    printList(first);

    // знищення списку
    deleteList(first);
    printf("Список знищено.\n");
    printList(first);
    return 0;
}
