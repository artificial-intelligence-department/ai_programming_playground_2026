/*
Self Practice. Algotester 40915 «Сусідні послідовні».
Автор: Illia Strazhets
Група: AI-13
Завдання: є масив з n цілих чисел. За одну операцію можна взяти два сусідні
елементи, що відрізняються на одиницю, і видалити менший з них. Чи можна
залишити лише одне число? Вивести TAK або NI.

Ідея розв'язку:
1) Число x видаляє лише сусід x + 1. Отже, найбільше число видалити нічим:
   воно має бути одне і саме воно залишиться.
2) Для іншого числа x дивимось на найближче БІЛЬШЕ число зліва і справа.
   Усе, що стоїть між ними та x, не більше за x і може бути видалене раніше.
   А саме більше число — перешкода: зникнути воно може лише завдяки ще
   більшому, тому далі за нього x нічого не «побачить».
   Висновок: x можна видалити, якщо хоча б одне з цих двох чисел дорівнює x + 1.
3) Найближче більше число знаходимо стеком.
*/
#include <iostream>
using namespace std;

// Вузол стеку
struct Node
{
    int value;
    Node *next;
};

// Стек цілих чисел на однозв'язному списку
struct Stack
{
    Node *top = nullptr;
};

// Кладе число на вершину стеку
void push(Stack &stack, int value)
{
    stack.top = new Node{value, stack.top};
}

// Знімає число з вершини; викликати лише для непорожнього стеку
void pop(Stack &stack)
{
    Node *node = stack.top;
    stack.top = node->next;
    delete node;
}

// Позначає в removable числа, для яких найближче більше число з одного боку
// дорівнює a[i] + 1. Прохід від start до кінця масиву з кроком step:
// крок 1 — шукаємо зліва, крок -1 — справа.
void checkSide(const int a[], bool removable[], int n, int start, int step)
{
    Stack stack;
    for (int i = start; i >= 0 && i < n; i += step)
    {
        // Менші та рівні числа вже не будуть найближчими більшими
        while (stack.top != nullptr && stack.top->value <= a[i])
            pop(stack);

        // На вершині — найближче більше число
        if (stack.top != nullptr && stack.top->value == a[i] + 1)
            removable[i] = true;

        push(stack, a[i]);
    }
    while (stack.top != nullptr) // звільнення пам'яті
        pop(stack);
}

// Чи можна залишити одне число: видалити не можна рівно одне — найбільше
bool canLeaveOne(const int a[], int n)
{
    bool *removable = new bool[n](); // () заповнює масив значеннями false
    checkSide(a, removable, n, 0, 1);
    checkSide(a, removable, n, n - 1, -1);

    int left = 0; // скільки чисел видалити неможливо
    for (int i = 0; i < n; i++)
        if (!removable[i])
            left++;

    delete[] removable;
    return left == 1;
}

// Головна функція: ввід масиву і вивід відповіді
int main()
{
    ios::sync_with_stdio(false); // прискорення вводу
    cin.tie(nullptr);

    int n = 0;
    cin >> n;
    if (cin.fail() || n < 1)
        return 0;

    int *a = new int[n];
    for (int i = 0; i < n; i++)
        cin >> a[i];

    cout << (canLeaveOne(a, n) ? "TAK" : "NI") << "\n";

    delete[] a;
    return 0;
}
