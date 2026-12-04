#include <iostream>
#include <cstring>

using namespace std;

// Елемент двозв'язного списку
struct DNode {
    int data;
    DNode* prev;
    DNode* next;

    DNode(int val) : data(val), prev(nullptr), next(nullptr) {}
};

// Двозв'язний список (структура без шаблонів)
struct DoublyList {
    DNode* first;
    DNode* last;
    int count;
};

// Ініціалізація порожнього списку
void initList(DoublyList& list) {
    list.first = nullptr;
    list.last = nullptr;
    list.count = 0;
}

// Повне очищення списку та звільнення динамічної пам'яті
void freeList(DoublyList& list) {
    DNode* cur = list.first;
    while (cur != nullptr) {
        DNode* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    list.first = nullptr;
    list.last = nullptr;
    list.count = 0;
}

// Швидкий пошук вузла за індексом з оптимізацією (з початку або з кінця)
DNode* findNode(const DoublyList& list, int index) {
    if (index < 0 || index >= list.count) {
        return nullptr;
    }
    if (index <= list.count / 2) {
        DNode* p = list.first;
        for (int i = 0; i < index; ++i) {
            p = p->next;
        }
        return p;
    } else {
        DNode* p = list.last;
        for (int i = list.count - 1; i > index; --i) {
            p = p->prev;
        }
        return p;
    }
}

// Вставка k елементів на позицію index
void insertAt(DoublyList& list, int index, int k, const int* values) {
    if (k <= 0) return;

    // Створюємо новий ланцюжок вузлів
    DNode* chainHead = new DNode(values[0]);
    DNode* chainTail = chainHead;
    for (int i = 1; i < k; ++i) {
        DNode* item = new DNode(values[i]);
        chainTail->next = item;
        item->prev = chainTail;
        chainTail = item;
    }

    if (list.count == 0) {
        // Список порожній
        list.first = chainHead;
        list.last = chainTail;
    } else if (index == 0) {
        // Вставка перед першим елементом
        chainTail->next = list.first;
        list.first->prev = chainTail;
        list.first = chainHead;
    } else if (index == list.count) {
        // Вставка після останнього елемента
        list.last->next = chainHead;
        chainHead->prev = list.last;
        list.last = chainTail;
    } else {
        // Вставка між існуючими вузлами
        DNode* target = findNode(list, index);
        DNode* leftNeighbor = target->prev;

        leftNeighbor->next = chainHead;
        chainHead->prev = leftNeighbor;

        chainTail->next = target;
        target->prev = chainTail;
    }

    list.count += k;
}

// Видалення k елементів, починаючи з позиції index
void removeRange(DoublyList& list, int index, int k) {
    if (k <= 0 || list.count == 0 || index < 0 || index >= list.count) {
        return;
    }

    DNode* startNode = findNode(list, index);
    DNode* endNode = startNode;
    int actuallyDeleted = 1;

    for (int i = 1; i < k; ++i) {
        if (endNode->next != nullptr) {
            endNode = endNode->next;
            actuallyDeleted++;
        } else {
            break;
        }
    }

    DNode* leftNeighbor = startNode->prev;
    DNode* rightNeighbor = endNode->next;

    if (leftNeighbor != nullptr) {
        leftNeighbor->next = rightNeighbor;
    } else {
        list.first = rightNeighbor;
    }

    if (rightNeighbor != nullptr) {
        rightNeighbor->prev = leftNeighbor;
    } else {
        list.last = leftNeighbor;
    }

    // Видаляємо всі від'єднані вузли
    DNode* cur = startNode;
    for (int i = 0; i < actuallyDeleted; ++i) {
        DNode* nextDel = cur->next;
        delete cur;
        cur = nextDel;
    }

    list.count -= actuallyDeleted;
}

// Отримання значення елемента
int getValue(const DoublyList& list, int index) {
    DNode* node = findNode(list, index);
    return node ? node->data : 0;
}

// Зміна значення елемента
void setValue(DoublyList& list, int index, int newVal) {
    DNode* node = findNode(list, index);
    if (node != nullptr) {
        node->data = newVal;
    }
}

// Перевантаження оператора << згідно з умовою задачі
ostream& operator<<(ostream& out, const DoublyList& list) {
    for (DNode* cur = list.first; cur != nullptr; cur = cur->next) {
        out << cur->data;
        if (cur->next != nullptr) {
            out << ' ';
        }
    }
    return out;
}

int main() {
    // Пришвидшення потоків вводу/виводу
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    DoublyList list;
    initList(list);

    int totalQueries = 0;
    if (!(cin >> totalQueries)) return 0;

    // Символьний буфер замість std::string
    char operation[16];

    while (totalQueries-- > 0) {
        cin >> operation;

        if (strcmp(operation, "insert") == 0) {
            int pos = 0, len = 0;
            cin >> pos >> len;
            int* buffer = new int[len];
            for (int i = 0; i < len; ++i) {
                cin >> buffer[i];
            }
            insertAt(list, pos, len, buffer);
            delete[] buffer;
        } else if (strcmp(operation, "erase") == 0) {
            int pos = 0, len = 0;
            cin >> pos >> len;
            removeRange(list, pos, len);
        } else if (strcmp(operation, "get") == 0) {
            int pos = 0;
            cin >> pos;
            cout << getValue(list, pos) << '\n';
        } else if (strcmp(operation, "set") == 0) {
            int pos = 0, val = 0;
            cin >> pos >> val;
            setValue(list, pos, val);
        } else if (strcmp(operation, "print") == 0) {
            cout << list << '\n';
        } else if (strcmp(operation, "size") == 0) {
            cout << list.count << '\n';
        }
    }

    freeList(list);
    return 0;
}