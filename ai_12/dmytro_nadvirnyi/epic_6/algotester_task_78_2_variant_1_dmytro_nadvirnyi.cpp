#include <iostream>
#include <cstring>

using namespace std;

// Шаблон класу вузла двозв'язного списку
template <typename T>
struct Node {
    T value;
    Node* prev;
    Node* next;

    Node(const T& val) : value(val), prev(nullptr), next(nullptr) {}
};

// Шаблон класу двозв'язного списку (вимога на 100% балів)
template <typename T>
class DoublyLinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int list_size;

    // Допоміжний метод: оптимізований пошук вузла за індексом (з голови або з хвоста)
    Node<T>* getNode(int index) const {
        if (index < 0 || index >= list_size) {
            return nullptr;
        }
        if (index < list_size / 2) {
            Node<T>* curr = head;
            for (int i = 0; i < index; ++i) {
                curr = curr->next;
            }
            return curr;
        } else {                       
            Node<T>* curr = tail; 
            for (int i = list_size - 1; i > index; --i) {
                curr = curr->prev; 
            }       
            return curr;
        }
    }

public:
    // Конструктор
    DoublyLinkedList() : head(nullptr), tail(nullptr), list_size(0) {}

    // Деструктор: автоматично звільняє всі виділені вузли
    ~DoublyLinkedList() {
        clear();
    }

    // Повне очищення списку
    void clear() {
        Node<T>* curr = head;
        while (curr != nullptr) {
            Node<T>* nextNode = curr->next;
            delete curr;
            curr = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        list_size = 0;
    }

    // Розмір списку
    int size() const {
        return list_size;
    }

    // Вставка послідовності елементів на позицію index
    void insert(int index, int count, const T* elements) {
        if (count <= 0) return;

        // Формуємо ланцюжок нових вузлів
        Node<T>* first_new = new Node<T>(elements[0]);
        Node<T>* last_new = first_new;
        for (int i = 1; i < count; ++i) {
            Node<T>* newNode = new Node<T>(elements[i]);
            last_new->next = newNode;
            newNode->prev = last_new;
            last_new = newNode;
        }

        if (head == nullptr) {
            // Список був порожнім
            head = first_new;
            tail = last_new;
        } else if (index == 0) {
            // Вставка на початок
            last_new->next = head;
            head->prev = last_new;
            head = first_new;
        } else if (index == list_size) {
            // Вставка в самий кінець
            tail->next = first_new;
            first_new->prev = tail;
            tail = last_new;
        } else {
            // Вставка в середину перед елементом index
            Node<T>* curr = getNode(index);
            Node<T>* before = curr->prev;

            before->next = first_new;
            first_new->prev = before;

            last_new->next = curr;
            curr->prev = last_new;
        }

        list_size += count;
    }

    // Видалення count елементів, починаючи з індексу index
    void erase(int index, int count) {
        if (count <= 0 || head == nullptr || index < 0 || index >= list_size) {
            return;
        }

        Node<T>* startNode = getNode(index);
        Node<T>* endNode = startNode;
        int actual_deleted = 0;

        for (int i = 0; i < count && endNode != nullptr; ++i) {
            actual_deleted++;
            if (i < count - 1 && endNode->next != nullptr) {
                endNode = endNode->next;
            } else if (i < count - 1) {
                break;
            }
        }

        Node<T>* before = startNode->prev;
        Node<T>* after = endNode->next;

        if (before != nullptr) {
            before->next = after;
        } else {
            head = after;
        }

        if (after != nullptr) {
            after->prev = before;
        } else {
            tail = before;
        }

        // Звільнення пам'яті видалених вузлів
        Node<T>* toDelete = startNode;
        for (int i = 0; i < actual_deleted; ++i) {
            Node<T>* nextDel = toDelete->next;
            delete toDelete;
            toDelete = nextDel;
        }

        list_size -= actual_deleted;
    }

    // Отримання значення елемента
    T get(int index) const {
        Node<T>* node = getNode(index);
        return node->value;
    }

    // Зміна значення елемента
    void set(int index, const T& val) {
        Node<T>* node = getNode(index);
        if (node != nullptr) {
            node->value = val;
        }
    }

    // Дружнє оголошення оператора <<
    template <typename U>
    friend ostream& operator<<(ostream& os, const DoublyLinkedList<U>& list);
};

// Перевантаження оператора << для друку списку через пробіл
template <typename T>
ostream& operator<<(ostream& os, const DoublyLinkedList<T>& list) {
    Node<T>* curr = list.head;
    while (curr != nullptr) {
        os << curr->value;
        if (curr->next != nullptr) {
            os << " ";
        }
        curr = curr->next;
    }
    return os;
}

int main() {
    // Пришвидшення вводу-виводу
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Екземпляр шаблону класу для типу int (100% балів)
    DoublyLinkedList<int> list;

    int q = 0;
    if (!(cin >> q)) return 0;

    // Замість std::string використовуємо C-рядок (масив char)
    char command[16];

    while (q > 0) {
        cin >> command;

        if (strcmp(command, "insert") == 0) {
            int index = 0, n = 0;
            cin >> index >> n;
            int* elements = new int[n];
            for (int i = 0; i < n; ++i) {
                cin >> elements[i];
            }
            list.insert(index, n, elements);
            delete[] elements;
        } else if (strcmp(command, "erase") == 0) {
            int index = 0, n = 0;
            cin >> index >> n;
            list.erase(index, n);
        } else if (strcmp(command, "size") == 0) {
            cout << list.size() << "\n";
        } else if (strcmp(command, "get") == 0) {
            int index = 0;
            cin >> index;
            cout << list.get(index) << "\n";
        } else if (strcmp(command, "set") == 0) {
            int index = 0, value = 0;
            cin >> index >> value;
            list.set(index, value);
        } else if (strcmp(command, "print") == 0) {
            cout << list << "\n";
        }

        q--;
    }

    return 0;
}