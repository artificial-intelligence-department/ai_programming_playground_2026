#include <iostream>

using namespace std;

//Пункт №16 - використано свою структура даних, щоб створити власний звʼязний список та реалізувати потім власний стек
struct Node {
int value;
int gcd;
//Пункт №17 - використано вказівник для зберігання адреси наступного вузла
Node* next;
};
int findGCD(int a, int b){
    while(b != 0){
        int tmp = b;
        b = a % b;
        a = tmp;
    }
    return a;
}
void push(Node* &top, int x){
    Node* newNode = new Node;
    newNode->value = x;
    if(top == nullptr){
        newNode->gcd = x;
    }else{
        newNode->gcd = findGCD(x, top->gcd);
    }
    newNode->next = top;
    top = newNode;
}
void pop(Node* &top){
    Node* tmp = top;
    top = top->next;
    delete tmp;
}

int main(){
    int n;
    cin >> n;
    Node* top = nullptr;
    for(int i = 0; i < n; i++){
        char operation;
        cin >> operation;
        switch(operation){
            case '+':{
                int x;
                cin >> x;
                push(top, x);
                //Пункт №11 - використано оператори continue та break, де continue завершує
                //поточну ітерацію циклу for і переходить до наступної, а break завершує виконання конструкції switch
                continue;
            }
            case '-':{
                pop(top);
                continue;
            }
            case '?':{
                cout << top->gcd << '\n';
                break;
        }
    }

}
while(top != nullptr){
    pop(top);
}
return 0;
}