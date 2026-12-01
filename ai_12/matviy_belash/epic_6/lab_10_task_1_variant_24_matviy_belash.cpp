#include <iostream>
#include <cstring>

using namespace std;

struct Name { char name[24]; };
struct NodeList { Name data; NodeList *prev; NodeList *next; };

void print_list(const NodeList* head){

    if(head == nullptr){
        cout << "Список порожній\n\n";
        return;
    }

    const NodeList* start = head;
    while(start->next != nullptr){
        start = start->next;
    }

    int i = 1;
    while(start != nullptr){
        cout << "Елемент " << i << ": " << start->data.name << endl;
        start = start->prev;
        i++;
    }
    cout << endl;

}

void add_Node(NodeList* &head, int &n){

    NodeList *p = new NodeList;
    cout << "Введіть ім'я нового елементу: ";
    cin.getline(p->data.name, 24);

    p->prev = nullptr;
    if(head != nullptr){
        head->prev = p;
    }
    p->next = head;
    head = p;
    n++;
    cout << endl;

    print_list(head);

}

void delete_Nodes_element(NodeList* &head, int &n){

    if(head == nullptr){
        cout << "Список порожній\n\n";
        return;
    }

    print_list(head);

    int d_e = 0;
    cout << "Введіть номер елементу, який хочете видалити: ";
    cin >> d_e;
    cin.ignore(1000, '\n');

    if(d_e < 1 || d_e > n){
        cout << "Такого номера немає\n\n";
        return;
    }

    NodeList *p = head;
    for(int i = 0; i < n - d_e; i++){
        p = p->next;
    }

    if(p->prev != nullptr){
        p->prev->next = p->next;
    } else {
        head = p->next;
    }
    if(p->next != nullptr){
        p->next->prev = p->prev;
    }
    delete p;
    n--;
    cout << endl;

    print_list(head);

}

NodeList* find_Node(NodeList* head, const char* key){

    NodeList* p = head;
    while(p != nullptr && p->next != nullptr){
        p = p->next;
    }
    while(p != nullptr){
        if(strcmp(p->data.name, key) == 0){
            return p;
        }
        p = p->prev;
    }
    return nullptr;

}

void add_K_around(NodeList* &head, int &n){

    if(head == nullptr){
        cout << "Список порожній\n\n";
        return;
    }

    char key[24];
    cout << "Введіть ключ (ім'я) елементу: ";
    cin.getline(key, 24);

    NodeList *x = find_Node(head, key);
    if(x == nullptr){
        cout << "Елемент з таким ключем не знайдено\n\n";
        return;
    }

    int k = 0;
    cout << "Введіть K: ";
    cin >> k;
    cin.ignore(1000, '\n');

    if(k < 1){
        cout << "K має бути більше 0\n\n";
        return;
    }

    cout << "Елементи, які будуть ПЕРЕД \"" << key << "\":\n";
    for(int i = 0; i < k; i++){
        NodeList *p = new NodeList;
        cout << "Ім'я " << i + 1 << ": ";
        cin.getline(p->data.name, 24);

        p->next = x->next;
        p->prev = x;
        if(x->next != nullptr){
            x->next->prev = p;
        }
        x->next = p;
        n++;
    }


    NodeList *cur = x;
    cout << "Елементи, які будуть ПІСЛЯ \"" << key << "\":\n";
    for(int i = 0; i < k; i++){
        NodeList *p = new NodeList;
        cout << "Ім'я " << i + 1 << ": ";
        cin.getline(p->data.name, 24);

        p->prev = cur->prev;
        p->next = cur;
        if(cur->prev != nullptr){
            cur->prev->next = p;
        } else {
            head = p;
        }
        cur->prev = p;
        cur = p;
        n++;
    }
    cout << endl;

    print_list(head);

}

void delete_list(NodeList* &head, int &n){

    while(head != nullptr){
        NodeList* t = head;
        head = head->next;
        delete t;
    }
    n = 0;
    cout << "Список видалено\n\n";

}

int main(){

    int v = 0;
    int n = 0;
    NodeList *head = nullptr;

    do{

        cout << "1 - Додати елемент списку\n";
        cout << "2 - Видалити елемент за номером\n";
        cout << "3 - Додати K елементів перед і після елемента з ключем\n";
        cout << "4 - Список елементів\n";
        cout << "5 - Видалити список\n";
        cout << "0 - Вийти\n";

        cout << "Введіть номер пункту: ";
        cin >> v;
        cin.ignore(1000, '\n');
        cout << endl;

        switch(v){
            case 1:
                add_Node(head, n);
                break;
            case 2:
                delete_Nodes_element(head, n);
                break;
            case 3:
                add_K_around(head, n);
                break;
            case 4:
                print_list(head);
                break;
            case 5:
                delete_list(head, n);
                break;
            case 0:
                break;
            default:
                cout << "Невірний пункт\n\n";
        }

    }while(v != 0);

    delete_list(head, n);

    return 0;
}
