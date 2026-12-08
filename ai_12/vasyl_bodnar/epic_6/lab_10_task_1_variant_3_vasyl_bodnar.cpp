#include <iostream>
#include <iomanip>

using namespace std;

struct Node {
    int key;
    Node *next = nullptr;
};
Node* createList(int count){
    Node *head = nullptr;   
    Node *tail = nullptr;   

    for (int i = 0; i < count; i++) {
        Node *p = new Node;     
        cin >> p->key;          

        if (head == nullptr) {  
            head = p;
            tail = p;
        } else {                
            tail->next = p;
            tail = p;
        }
    }
    return head;
}
void printList(Node *head){
    if(head == nullptr){
        cout << "Помилка: список порожній." << endl;
        return;
    }
    for (Node *p = head; p != nullptr; p = p->next){
    cout << p->key << ' ';
    }
    cout << endl;
}
void deleteElements(Node *&head, int K, int num){
    if(head == nullptr || num < 1) return;
    if(num == 1){
        for(int i=0;i<K && head != nullptr;i++){
            Node *cur = head;
            head = head->next;
            delete cur;
        }
        return;
    }

    Node *prev = head;
    for(int t=1;t<num-1;t++){
        prev = prev->next;
        if(prev == nullptr){
            return;
        }
    }

    for(int i=0;i<K && prev->next != nullptr;i++){
        Node *cur = prev->next;
        prev->next = cur->next;
        delete cur;
    }
}
void addElement(Node *&head, int key, int value){
    if(head == nullptr) return;
    if(head->key==key){
        Node *p = new Node;
        p->key = value;
        p->next = head;
        head = p;
        return;
    }

    Node *prev = head; 
    while(prev->next != nullptr && prev->next->key != key){
        prev = prev->next;
    }
    if(prev->next == nullptr) return;
    Node *cur = new Node;
    cur->key = value;
    cur->next = prev->next;
    prev->next = cur;
}
void freeList(Node *&head){
    while(head != nullptr){
        Node *cur = head;
        head = head->next;
        delete cur;
    }
    return;
}

int main(){
    int n = 0;
    cout << "Введіть кількість елементів списку: ";
    cin >> n;
    cout << "Введіть усі " << n << " елементів через пробіл: "; 
    Node *head = createList(n);
    cout << "Початковий список: \n";
    printList(head);

    int K = 0;
    cout << "\nСкільки елементів видалити? ";
    cin >> K;
    int num = 0;
    cout << "З котрого елемента починати видалення? ";
    cin >> num;
    deleteElements(head, K, num);
    cout << "Список після видалення елементів: \n";
    printList(head);

    int key = 0;
    cout << "\nПеред елементом з яким вмістом вставити новий? ";
    cin >> key;
    int value = 0;
    cout << "Введіть значення нового елемента: ";
    cin >> value;
    addElement(head, key, value);
    cout << "Список після додавання елемента: \n";
    printList(head);

    freeList(head);

    return 0;
}