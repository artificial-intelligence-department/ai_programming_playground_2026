#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    char *key;
    Node* next;
    Node* prev;
};

struct List {
    Node* head;
    Node* tail;
    int size;
};

Node *make_node(const char *text) {
    Node *node = new Node {new char[strlen(text) + 1], nullptr, nullptr};
    strcpy(node->key, text);
    return node;
}

void add_to_end(List &list, const char *text) {
    Node *node = make_node(text);
    node -> prev = list.tail;
    if (list.tail) list.tail -> next = node;
    else list.head = node;
    list.tail = node;
    list.size++;
}

Node *find_by_key(const List &list, const char *s_key) {
    for (Node *current = list.head; current != nullptr; current = current->next) 
        if (!strcmp(current->key, s_key)) return current;
    return nullptr;
}

bool delete_by_key(List &list, const char *s_key) {
    Node* node = find_by_key(list, s_key);
    if (node == nullptr) return false;
    
    if ((node -> prev) != nullptr) node -> prev -> next = node -> next;
    else list.head = node -> next;

    if ((node -> next) != nullptr) node -> next -> prev = node -> prev;
    else list.tail = node -> prev;

    delete[] node -> key;
    delete node;
    list.size--;
    return true;
}

bool add_after_key(List &list, const char *s_key, int k, const char *new_keys[]) {
    Node* after = find_by_key(list, s_key);
    if (!after) return false;
    Node* before = after -> next;
    Node* old_tail = list.tail;
    list.tail = after;
    for (int i {0}; i < k; i++) {
        add_to_end(list, new_keys[i]);
    }
    if (before) {
        list.tail -> next = before;
        before -> prev = list.tail;
        list.tail = old_tail;
    }
    return true;
}

void print_list(const List &list) {
    if (list.head == nullptr) {cout << "список порожній." << endl; return;}

    for (Node* current = list.head; current != nullptr; current = current -> next) 
        cout << current -> key << ' ';
    cout << endl;
}

void free_list(List &list) {
    Node *next_node = nullptr;
    for (Node* current = list.head; current != nullptr; current = next_node) {
        next_node = current -> next;
        delete[] current -> key;
        delete current;
    }
    list.head = nullptr;
    list.tail = nullptr;
    list.size = 0;
}

const int key_size {100};
const int max_k {10};

bool read_key(char *key) {
    cin.width(key_size);
    if (cin >> key) return true;
    cout << "Помилка: некоректний ввід." << endl;
    return false;
}

bool add_item(List &list) {
    char key[key_size];
    cout << "Ключ: ";
    if (!read_key(key)) return false;
    add_to_end(list, key);
    return true;
}

bool delete_item(List &list) {
    char key[key_size];
    cout << "Ключ для видалення: ";
    if (!read_key(key)) return false;
    if (!delete_by_key(list, key)) cout << "Ключа не знайдено." << endl;
    return true;
}

bool add_k_items(List &list) {
    char key[key_size];
    char words[max_k][key_size];
    const char *new_keys[max_k];
    int k;
    cout << "Додати після ключа: ";
    if (!read_key(key)) return false;
    cout << "K: ";
    if (!(cin >> k) || k < 1 || k > max_k) {
        cout << "Помилка: K має бути числом від 1 до " << max_k << "." << endl;
        return false;
    }
    for (int i {0}; i < k; i++) {
        cout << "Новий ключ " << i + 1 << ": ";
        if (!read_key(words[i])) return false;
        new_keys[i] = words[i];
    }
    if (!add_after_key(list, key, k, new_keys)) cout << "Ключа не знайдено." << endl;
    return true;
}

void print_menu() {
    printf("==============Меню==============\n");
    printf("1 - Додати елемент у кінець\n");
    printf("2 - Видалити елемент за ключем\n");
    printf("3 - Додати K елементів після ключа\n");
    printf("4 - Вивести список\n");
    printf("0 - Вийти\n");
    printf("================================\n");
    printf("Ваш вибір: ");
}

bool read_menu_choice(int &choice) {
    if (!(cin >> choice)) {
        if (cin.eof()) {
            choice = 0;
            cout << "EOF" << endl;
            return true;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Помилка: введіть номер пункту меню." << endl;
        return false;
    }
    if (choice < 0 || choice > 4) {
        cout << "Помилка: пункту " << choice << " немає в меню." << endl;
        return false;
    }
    return true;
}

void run_menu(List &list) {
    int choice {-1};
    do {
        print_menu();
        if (!read_menu_choice(choice)) {
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: if (!add_item(list)) choice = 0;    break;
            case 2: if (!delete_item(list)) choice = 0; break;
            case 3: if (!add_k_items(list)) choice = 0; break;
            case 4: cout << "Поточний список: "; print_list(list); break;
            case 0: printf("Роботу програми завершено.\n"); break;
        }

        cout << "Поточний список: "; print_list(list);
    } while (choice != 0);
}

int main() {
    List list {nullptr, nullptr, 0};
    run_menu(list);
    free_list(list);
}