// Self Practice (Algotester) - задача «Всеукраїнська олімпіада»
// порядок обчислення дужок: власний стек на однозв'язному списку

#include <cstdio>
#include <cstring>

const int MAX_LEN = 100005;

// вузол стеку: позиція відкриваючої дужки
struct StackNode {
    int pos;
    StackNode *next;
};

void push(StackNode *&top, int pos) {
    StackNode *node = new StackNode;
    node->pos = pos;
    node->next = top;
    top = node;
}

int pop(StackNode *&top) {
    StackNode *node = top;
    int pos = node->pos;
    top = node->next;
    delete node;
    return pos;
}

void freeStack(StackNode *&top) {
    while (top != NULL) {
        pop(top);
    }
}

char s[MAX_LEN];

int main() {
    if (scanf("%100004s", s) != 1) {
        return 0;
    }
    int len = strlen(s);
    // кількість пар = кількість відкриваючих дужок
    int pairs = 0;
    for (int i = 0; i < len; i++) {
        if (s[i] == '(') {
            pairs++;
        }
    }
    printf("%d\n", pairs);
    // пара обчислюється в момент, коли закривається її дужка
    StackNode *top = NULL;
    for (int i = 0; i < len; i++) {
        if (s[i] == '(') {
            push(top, i + 1);
        } else if (s[i] == ')') {
            int open = pop(top);
            printf("%d %d\n", open, i + 1);
        }
    }
    freeStack(top);
    return 0;
}
