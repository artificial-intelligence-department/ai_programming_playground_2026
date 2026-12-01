#include <iostream>
using namespace std;
struct Node {
    int key;
    Node* next;
};
Node* List(int n){
    Node* head=nullptr;
    Node* tail=nullptr;
    for (int i=0; i<n; i++){
        Node* p=new Node;
        cin>>p->key;
        p->next=nullptr;
        if (head==nullptr){
            head=p;
        }
        else{
            tail->next=p;
        }
        tail=p;
    }
    return head;
}
void printList(Node* head){
    if (head==nullptr){
        cout<<"Список порожній "<<endl;;
        return;
    }
    for (Node* p=head; p!=nullptr; p=p->next){
        cout<<p->key<<' ';
    }
    cout<<endl;
}
bool remove(Node*& head, int key){
    if (head==nullptr){
        return false;
    }
    if (head->key==key){
        Node* del=head;
        head=head->next;
        delete del;
        return true;
    }
    Node* prev=head;
    while(prev->next!=nullptr && prev->next->key!=key){
        prev=prev->next;
    }
    if (prev->next==nullptr){
        return false;
    }
    Node* p=new Node;
    Node* del=prev->next;
    prev->next=del->next;
    delete del;
    return true;
}
bool insert(Node*& head,int key, int value){
    if (head==nullptr){
        return false;
    }
    if (head->key==key){
        Node* p=new Node;
        p->key=value;
        p->next=head;
        head=p;
        return true;
    }
    Node* prev = head;
    while (prev->next != nullptr && prev->next->key != key) {
        prev = prev->next;
    }
    if (prev->next == nullptr) {
        return false;
    }
    Node* p=new Node;
    p->key = value;
    p->next = prev->next;
    prev->next = p;
    return true;
}
void destroy(Node*& head){
    while(head!=nullptr){
        Node* del=head;
        head=head->next;
        delete del;
    }
}
int main()
{
    int n;
    cout<<"Кількість елементів: ";
    cin>>n;
    cout<<"Введіть "<<n<<" цілих чисел:  ";
    Node* head=List(n);
    cout<<"Створений список: ";
    printList(head);
    int key;
    cout<<"Ключ елемента для видалення: ";
    cin>>key;
    if (remove(head,key)){
        cout<<"Після видалення: ";
        printList(head);
    }
    else{
        cout<<"Елемент з ключем "<<key<<" не знайдено"<<endl;
    }
    int value;
    cout<<"Перед яким ключем вставити: ";
    cin>>key;
    cout<<"Яке значення вставити: ";
    cin>>value;
    if (insert(head,key,value)){
        cout<<"Після вставки: ";
        printList(head);
    }
    else{
        cout<<"Елемент з ключем "<<key<<" не знайдено"<<endl;
    }
    destroy(head);
    cout<<"Після знищення: ";
    printList(head);
    return 0;
}