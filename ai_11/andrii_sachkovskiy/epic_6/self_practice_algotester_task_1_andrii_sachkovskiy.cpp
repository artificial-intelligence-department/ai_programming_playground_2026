/*
 * Задача: self_practice_algotester_task_1 «Спільне у змінного»
 * Автор: Сачковський Андрій
 * Група: AI-11
 */
//суть задачі користовач водить кількість операцій далі +x додати число в стек, - забрати останнє додане, ? вивести найбільший спільний дільник усіх чисел у стеку
#include <iostream>
using namespace std;

//стек
struct Node {
    int value;
    Node *next;
};

int main(){
    int n;
    cin >> n;

    Node *vershyna = nullptr;

    for (int i = 0; i < n; i++) {
        char op; 
        cin >> op;
//якщо плюс додаємо в стек число мінус забираємо 
        if (op == '+') {
            int x;
            cin >> x;
            Node *nov = new Node;
            if (vershyna == nullptr)
                nov->value = x;
            else {//шукаємо спільний дільник через алгорит еквілда просто ділиш більше на менше береш остачу так до нуля
 
                int a = x, b = vershyna->value;
                while (b != 0) {
                    int t = a % b;
                    a = b; 
                    b = t;
                }
                nov->value = a; 
            }
            nov->next = vershyna;  
            vershyna = nov; 
        }
        else if (op == '-') {
            Node *t = vershyna;
            vershyna = t->next;
            delete t;
        }
        else if (op == '?') {
            cout << vershyna->value << "\n";
        }
    }

    while (vershyna != nullptr) {
        Node *t = vershyna;
        vershyna = vershyna->next;
        delete t;
    }
    return 0;
}