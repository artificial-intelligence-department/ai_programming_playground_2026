/*
Лабораторна робота N10, варіант 25
Нечай Артем
ШІ-12
*/
#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    char* key;
    Node* prev = nullptr;
    Node* next = nullptr;

    Node(char* str_add) : key(str_add) {}
};


struct List {
    int count = 0;
    Node* tail = nullptr;
    Node* head = nullptr;
};


List* create() {
    return new List;
}


Node* find_by_key(List* list, char* by_key) {
    Node* node_old = list->head;
    while (node_old != nullptr && strcmp(by_key, node_old->key) != 0) {
        node_old = node_old->next;
    }
    return node_old;
}


void append(List* list, char* str_copy_from) {
    char *char_array = new char[256];
    int i = 0;
    while (*str_copy_from != '\0') {
        char_array[i++] = *(str_copy_from++);
    }
    char_array[i] = '\0';
    Node* node_new = new Node(char_array);

    node_new->prev = list->tail;
    if (list->tail != nullptr)
        list->tail->next = node_new;
    list->tail = node_new;
    if (list->head == nullptr)
        list->head = node_new;

    ++list->count;

    cout << "Додано елемент в кінець списку з ключем: " << node_new->key << "\n";
}


void insert_before_by_number(List* list, int n, char* str_copy_from) {
    if (list->count < n) { 
        append(list, str_copy_from); 
        return; 
    }

    Node* node_old = list->head;
    
    for (int i = 1; i < n; ++i)
        node_old = node_old->next;

    char *char_array = new char[256];
    int i = 0;
    while (*str_copy_from != '\0') {
        char_array[i++] = *(str_copy_from++);
    }
    char_array[i] = '\0';
    Node* node_new = new Node(char_array);

    node_new->next = node_old;
    if (node_old->prev != nullptr) {
        node_old->prev->next = node_new;
        node_new->prev = node_old->prev;
    }
    
    node_old->prev = node_new;
    if (list->head == node_old) {
        list->head = node_new;
    }

    ++list->count;
    
    cout << "Перед елементом за номером " << n << " додано елемент з ключем: " << node_new->key << "\n";
}


void delete_by_key(List* list, char* by_key) {
    Node* node_old = find_by_key(list, by_key);
    if (node_old == nullptr) {
        cout << "Не знайдено елементу з таких ключем\n";
        return;
    }

    cout << "Видалено елемент за ключем: " << node_old->key << "\n";

    if (list->tail == node_old)
        list->tail = node_old->prev;
    if (list->head == node_old)
        list->head = node_old->next;

    if (node_old->prev != nullptr)
        node_old->prev->next = node_old->next;
    if (node_old->next != nullptr)
        node_old->next->prev = node_old->prev;

    delete[] node_old->key;
    delete node_old;

    --list->count;
}


ostream& operator<<(ostream& os, Node& node) {
    os << "Ключ: ";
    char* str = node.key;
    while (*str != '\0') {
        os << *(str++);
    }
    return os;
}


void print(List* list) {
    Node* node = list->head;

    if (node == nullptr) {
        cout << "Список порожній.\n";
        return;
    }
    while (node != nullptr) {
        cout << *node << "\n";
        node = node->next;
    }
}


void clear(List* list) {
    Node* node = list->head;
    while (node != nullptr) {
        Node* t = node;
        node = node->next;
        delete[] t->key;
        delete t;
    }
    delete list;
}


int main() {
    List* list = create();

    char input_buff[256];

    bool menu = true;
    while (menu) {
        cout << "\n";
        cout << "1 - Додати k нових елементів перед елементом за номером\n"
            "(введіть розмір списку + 1, для додавання в кінець)\n";
        cout << "2 - Видалити елемент за ключем\n";
        cout << "3 - Друк списку\n";
        cout << "4 - Знищити список і завершити програму\n";

        int v;
        cin >> v;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(256, '\n');
            cout << "Введіть цифровий тип даних.\n";
            continue;
        }
        if (v < 1 || v > 4) {
            cout << "Введіть число від 1 до 4\n";
            continue;
        }
        
        if (v == 1) {
            cout << "Введіть кількість нових елементів: ";
            int k;
            cin >> k;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(256, '\n');
                cout << "Не цифровий тип даних.\n";
                continue;
            }
            if (k <= 0) {
                cout << "Число не може бути менше за 1\n";
                continue;
            }

            cout << "Введіть номер елемента: ";
            int n;
            cin >> n;
            if (cin.fail()) {
                cin.clear();
                cin.ignore(256, '\n');
                cout << "Не цифровий тип даних.\n";
                continue;
            }
            if (n <= 0) {
                cout << "Число не може бути менше за 1\n";
                continue;
            }

            cin.ignore(256, '\n');
            for (int i = 0; i < k; ++i) {
                cout << "Введіть ключ елементу: ";
                fgets(input_buff, 256, stdin);
                int length = strlen(input_buff);
                if (length > 0 && input_buff[--length] == '\n')
                    input_buff[length] = '\0';
                insert_before_by_number(list, n+i, input_buff);
                print(list);
            }

        } else if (v == 2) {
            cout << "Введіть ключ за яким видалити елемент: ";
            cin.ignore(256, '\n');
            fgets(input_buff, 256, stdin);
            int length = strlen(input_buff);
            if (length > 0 && input_buff[--length] == '\n')
                input_buff[length] = '\0';
            delete_by_key(list, input_buff);
            print(list);
        }

        else if (v == 3) {
            print(list);
        }

        else if (v == 4) {
            break;
        }
    }

    clear(list);

    return 0;
}