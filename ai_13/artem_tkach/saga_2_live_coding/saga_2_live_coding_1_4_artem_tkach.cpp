#include <cstdio> 
#include <cstring>

struct Prescription {
    char name[21];
    int qty;
};

struct Deque {
    int head = 500;
    int tail = 500;
    Prescription list[1000];
    int size = 0;

};

struct Pharmacy {
    Deque d;
    int cnt = 0;
};

void pushTail(Deque& d, char* name, int qty) {
    char strName[21];
    strcpy(strName, name);
    d.list[++d.tail] = { strName, qty}; // [head, , , , ,... , , tail] 
    d.size++;
}

void pushHead(Deque& d, char* name, int qty) {
    d.list[--d.head] = {};                      // Скопіювати ім'я і створити рецепт з ним
    d.size++;
}

void pop(Deque& d) {
    if (d.size == 0) {return;}
    char* name = d.list[d.head].name;
    int qty = d.list[d.head].qty;
    d.list[d.head] = {};
    d.size--;
    printf("%s %d\n", name, qty);
}

void print(const Deque& d) {
    for (int i = 0; i<d.size; i++) {
        printf("%s %d\n", d.list[i].name, d.list[i].qty);
    }
}

int main() {
    int n;
    char cmd[10];
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {  // Порівнювати ввід з заданими командами, відповідно запускати pushHead, pushTail, pop, print
        if (strcmp(cmd, "ADD") == 0) {
            char name[21];
            scanf("%s", &name);
        }
    }

}