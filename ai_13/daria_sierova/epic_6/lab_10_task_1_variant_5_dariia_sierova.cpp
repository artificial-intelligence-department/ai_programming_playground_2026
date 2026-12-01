/*5. Записи в лінійному списку містять ключове поле типу int. Сформувати однонаправлений
список. Знищити з нього К елементів, починаючи із заданого номера, додати К елементів,
починаючи із заданого номера;*/
#include <iostream>
using namespace std;

struct Node{
    int key;
    Node *next;
};
//додати ел в кінець списку
void pushback(Node *&head, int num){
    Node *newNode = new Node{num, nullptr};

    if(head == nullptr){
        head = newNode;
        return;
    }

    Node* p = head;
    while(p->next != nullptr){
        p = p->next;
    }
    p->next = newNode;
}

//1створення списку
Node* createlist(int n){ //поверне адресу 1 вузла
    Node* head = nullptr;
    cout << "Введіть " << n <<" елементів" << ": ";
    for (int i = 1; i <= n; i++) {
        int val;
        cin >> val;
        pushback(head, val);
    }
    return head;
}

// 2друк списку
void printlist(Node *head) {
    if (head == nullptr) {
        cout << "Список порожній!\n";
        return;
    }
    cout << "Список: ";
    for (Node *p = head; p != nullptr; p = p->next) {
        cout << p->key << "  ";
    }
    cout << "\n";
}

// 3а видалення к ел
void deleteK(Node *&head, int pos, int k) {
    if (head == nullptr || k <= 0 || pos <= 0) {
        cout << "Неможливо виконати видалення (список порожній або некоректні параметри).\n";
        return;
    }
    // якщо видалення з 1 елемента
    if (pos == 1) {
        for (int i = 0; i < k && head != nullptr; i++) {
            Node *t = head;
            head = head->next;
            delete t;
        }
        return;
    }
    // шукаємо вузол перед позицією pos (pos - 1)
    Node *prev = head;
    for (int i = 1; i < pos - 1 && prev != nullptr; i++) {
        prev = prev->next;
    }

    if (prev == nullptr || prev->next == nullptr) {
        cout << "Помилка: позиція " << pos << " виходить за межі списку.\n";
        return;
    }
    // видаляємо K вузлів підряд після prev
    for (int i = 0; i < k && prev->next != nullptr; i++) {
        Node *cur = prev->next;
        prev->next = cur->next;
        delete cur;
    }
}

// 3б додавання 
void insertK(Node *&head, int pos, int k) {
    if (k <= 0 || pos <= 0) {
        cout << "Некоректні параметри вставки.\n";
        return;
    }
    Node *prev = nullptr;
    // якщо не на перше місце, шукаємо pos - 1
    if (pos > 1) {
        prev = head;
        for (int i = 1; i < pos - 1 && prev != nullptr; i++) {
            prev = prev->next;
        }
        if (prev == nullptr) {
            cout << "Помилка: позиція " << pos << " виходить за межі списку.\n";
            return;
        }
    }

    // додаємо к ел
    for (int i = 0; i < k; i++) {
        int val;
        cout << "Введіть новий елемент #" << (i + 1) << ": ";
        cin >> val;
        Node *newNode = new Node{val, nullptr};

        if (pos == 1 && i == 0) {
            newNode->next = head;
            head = newNode;
            prev = head;
        } else {
            newNode->next = prev->next;
            prev->next = newNode;
            prev = newNode;
        }
    }
}
// 5 знищення списку
void destroylist(Node *&head) {
    while (head != nullptr) {
        Node *t = head;
        head = head->next;
        delete t;
    }
}

int main() {
    int n, pos, k;
    // створення та друк списку
    cout << "Скільки елементів створити у списку? ";
    cin >> n;
    Node *head = createlist(n);
    printlist(head);
    // знищення к ел
    cout << "Знищення\n";
    cout << "З якого номера почати знищення (нумерація з 1)? ";
    cin >> pos;
    cout << "Скільки елементів знищити? ";
    cin >> k;
    deleteK(head, pos, k);
    printlist(head);
    // додавання к ел
    cout << "Додавання\n";
    cout << "З якого номера почати додавання (нумерація з 1)? ";
    cin >> pos;
    cout << "Скільки елементів додати? ";
    cin >> k;
    insertK(head, pos, k);
    printlist(head);
    // знищення списку
    destroylist(head);
    printlist(head); //перевірка чи порожній
    return 0;
}
