/*
 * Задача: self_practice_algotester_task_3 Всеукраїнська олімпіада 
 * Автор: Сачковський Андрій
 * Група: AI-11
 */
//суть завдання користовач водить якийсь мат вираз наша задача вивести кількількість пар дужок також їх позиції виводити потрібно від найглибшої дужки з
//зліва на право
#include <iostream>
#include <cstring>       
using namespace std;

struct Viraz {
    char tekst[100001];
    int dovzh;
};

//стек
struct Node {
    int pos;
    Node *next;
};

Viraz viraz;

int main(){
//користовач водить дані рахуємо кілкьість пар
    cin.getline(viraz.tekst, 100001); 
    viraz.dovzh = strlen(viraz.tekst);
    int kilkPar = 0;
    for (int i = 0; i < viraz.dovzh; i++) {  
        if (viraz.tekst[i] == '(')
            kilkPar++;
    }

    cout << kilkPar << endl;

    Node *vershyna = nullptr; 
    for (int i = 0; i < viraz.dovzh; i++) {
   //відриваюча дужка ложиться в стек закриваюча забирає
        if (viraz.tekst[i] == '(') {

            Node *n = new Node;
            n->pos = i + 1;
            n->next = vershyna;
            vershyna = n;
        }
        else if (viraz.tekst[i] == ')') {

            Node *t = vershyna;
            cout << t->pos << " " << i + 1 << "\n";
            vershyna = t->next;
            delete t;
        }

    }

    return 0;
}