// Self Practice (Algotester) - задача «Максимальне щастя»
// цукерки зберігаю у двозв'язному списку і "з'їдаю" їх, вилучаючи вузли

#include <cstdio>

struct Candy {
    int value;      // 4 або 7
    Candy *prev;
    Candy *next;
};

// вилучаю вузол і повертаю суму сусідів у момент з'їдання
long long eat(Candy *c) {
    long long gain = c->prev->value + c->next->value;
    c->prev->next = c->next;
    c->next->prev = c->prev;
    delete c;
    return gain;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }
    Candy *head = NULL;
    Candy *tail = NULL;
    for (int i = 0; i < n; i++) {
        Candy *c = new Candy;
        if (scanf("%d", &c->value) != 1) {
            c->value = 4;
        }
        c->next = NULL;
        c->prev = tail;
        if (tail == NULL) {
            head = c;
        } else {
            tail->next = c;
        }
        tail = c;
    }

    long long happiness = 0;

    // етап 1: з'їдаю всі внутрішні четвірки, поки сімки ще стоять поруч
    // група четвірок між x і y: їм з того боку, де сусід більший
    Candy *p = head->next;
    while (p != tail) {
        if (p->value != 4) {
            p = p->next;
            continue;
        }
        Candy *first = p;                 // перша четвірка групи
        Candy *last = p;
        while (last->next != tail && last->next->value == 4) {
            last = last->next;
        }
        Candy *left = first->prev;        // сусіди групи
        Candy *right = last->next;
        if (right->value >= left->value) {
            // з'їдаю справа наліво: сусід справа завжди right
            while (right->prev != left) {
                happiness += eat(right->prev);
            }
        } else {
            while (left->next != right) {
                happiness += eat(left->next);
            }
        }
        p = right;
    }

    // етап 2: залишились лише внутрішні сімки
    int sevens = 0;
    for (Candy *q = head->next; q != tail; q = q->next) {
        sevens++;
    }
    // поки сімок хоча б 3, з'їдаю другу: обидва сусіди - сімки (+14)
    while (sevens >= 3) {
        happiness += eat(head->next->next);
        sevens--;
    }
    // з двох сімок спершу з'їдаю ту, що біля більшого краю
    if (sevens == 2) {
        if (tail->value >= head->value) {
            happiness += eat(tail->prev);
        } else {
            happiness += eat(head->next);
        }
        sevens--;
    }
    if (sevens == 1) {
        happiness += eat(head->next);
    }

    printf("%lld\n", happiness);
    delete head;
    delete tail;
    return 0;
}
