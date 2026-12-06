// Всеукраїнська олімпіада, Челяда Андрій, ШІ-13

#include <iostream>
#include <string>

using namespace std;

//Вимога 16: використано свою структуру даних - вузол стеку (позиція дужки + вказівник на наступний вузол)
struct Node{
    int pos;
    Node* next;
};

// пара дужок: де відкривається і де закривається
struct Pair{
    int open;
    int close;
};

// кладемо позицію відкриваючої дужки на верх стеку
void push(Node*& top, int pos){
    Node* newNode = new Node;
    newNode->pos = pos;
    newNode->next = top; // новий вузол вказує на старий верх
    top = newNode;       // тепер верх стеку - новий вузол
}

// забираємо верхню позицію зі стеку і повертаємо її
int pop(Node*& top){
    Node* old = top;
    int pos = old->pos;
    top = top->next; // верхом стає наступний вузол
    delete old;
    return pos;
}

int main(){
    string s;
    cin >> s;
    int len = s.length();

    //Вимога 17: використано вказівники - верх стеку і динамічний масив пар
    Node* top = nullptr;
    Pair* result = new Pair[len / 2 + 1];
    int count = 0;

    int i = 0;
    //Вимога 9: використаний while цикл - проходимо по виразу посимвольно
    while(i < len){
        if(s[i] == '('){
            push(top, i + 1); // +1 бо в умові нумерація з 1
        }
        else if(s[i] == ')'){
            // закриваюча дужка - її пара це остання відкрита, тобто верх стеку
            result[count].open = pop(top);
            result[count].close = i + 1;
            count++;
        }
        i++;
    }

    cout << count << "\n";
    for(int j = 0; j < count; j++){
        cout << result[j].open << " " << result[j].close << "\n";
    }

    delete[] result;
    return 0;
}
