#include <iostream>

using namespace std;

struct Node {
    int key;
    Node* prev;
    Node* next;
};

struct RingList {
    Node *head;
    Node *tail;
};

RingList* createringlist() {
    RingList* tmp = new RingList;
    tmp->head = tmp->tail = nullptr;
    return tmp;
}

void push(RingList* list, const int data) {
    Node* tmp = new Node;
    tmp->key = data;
    tmp->next = list->head;
    tmp->prev = list->tail;

    if (list->head == nullptr) {
        list->head = list->tail = tmp;
        tmp->next = tmp->prev = tmp;
    } else {
        tmp->next = list->head;
        tmp->prev = list->tail;
        list->tail->next = tmp;
        list->head->prev = tmp;
        list->tail = tmp;
    }
}

long long findmin(long long a, long long b) {
    if (a > b) return b;
    else return a;
}  


long long a[2000][2000];

int main() {
    int n;
    cin >> n;
    long long c[n];
    RingList* b = createringlist();
    for (int i = 0; i < n; i++) {
        cin >> c[i];
        push(b, c[i]);
    }
    long long pr;
    cin >> pr;
    long long p[n];
    RingList* r = createringlist();
    for (int i = 0; i < n; i++) {
        cin >> p[i];
        push(r, p[i]);
    }
    Node* t = r->head;
    for (int i = 0; i < n; i++) {
        int min = 1000000;
        for (int j = 0; j < n; j++) {
            min = findmin(min, t->key);
            t = t->next;
            a[i][j] = min;
        }
        t = t->next;
    }
    long long res = 1e18;
    for (int i = 0; i < n; i++) {
        long long restmp = i*pr;
        for (int j = 0; j < n; j++) {
            restmp += a[j][i]*c[j];
        }
        res = findmin(res, restmp);
    }
    cout << res;

}