/*
 * Задача: self_practice_algotester_task_2 «Дивний порядок
 * Автор: Сачковський Андрій
 * Група: AI-11
 */
//суть завдання користовач водить спочатку числа по яким ми будемо робити розташування порядку відо 1 до n
//якщо число 0 то номер члена порядку стає на перше місце якщо число х більше нуля то номер порядку стає за номером x
//також важливо користавач не може вести так шо номер члена стояв за номером якого не існує
#include <iostream>
using namespace std;

//список
struct Node {
    int value;
    Node *next;
};

Node *where[200001];

int main(){
    int n;
    cin >> n;

    Node *head = nullptr;
//користовач водить дані
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;

        Node *nov = new Node;
        nov->value = i;
        where[i] = nov; 
//якщо 0 то міняємо голову якщо число то перенаправляємо вказівник на того хто після x
        if (x == 0) {

            nov->next = head;
            head = nov;
        }
        else {
  
            Node *p = where[x];
            nov->next = p->next;
            p->next = nov;  
        }
    }

    Node *p = head;
    while (p != nullptr) {
        cout << p->value;
        if (p->next != nullptr) cout << " "; 
        p = p->next;
    }
    cout << endl;

    while (head != nullptr) {
        Node *t = head;
        head = head->next;
        delete t;
    }
    return 0;
}