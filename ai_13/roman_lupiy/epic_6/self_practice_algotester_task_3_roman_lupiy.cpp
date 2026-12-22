#include <iostream>
using namespace std;

struct Item {
    int val;
    Item* next;
};

void stackPush(Item*& top, int& len, Item* node) {
    node->next = top;
    top = node;
    len++;
}

void stackPop(Item*& top, int& len) {
    Item* del = top;
    top = top->next;
    delete del;
    len--;
}

int main() {
    int n;
    if (!(cin >> n) || n <= 0) return 0;

    Item* first = nullptr;
    Item* last = nullptr;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        Item* node = new Item{x, nullptr};
        if (!first) first = node;
        else last->next = node;
        last = node;
    }

    Item* top = nullptr;
    int len = 0;
    long long score = 0;

    Item* curr = first->next;
    stackPush(top, len, first);

    while (curr != nullptr) {
        Item* nextItem = curr->next;
        if (curr->val == 7) {
            while (len > 1 && top->val == 4) {
                stackPop(top, len);
                score += top->val + curr->val;
            }
            stackPush(top, len, curr);
        } else if (nextItem != nullptr && top->val == 7) {
            score += top->val + nextItem->val;
            delete curr;
        } else {
            stackPush(top, len, curr);
        }
        curr = nextItem;
    }

    // Розворот списку для відновлення початкового порядку
    Item* prev = nullptr;
    curr = top;
    while (curr != nullptr) {
        Item* nxt = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nxt;
    }
    top = prev;

    if (len > 2) {
        Item* anchor = (top->val == 4) ? top->next : top;
        for (Item* it = anchor->next; it->next != nullptr; it = it->next) {
            score += anchor->val + it->next->val;
        }
        if (anchor != top) {
            score += top->val + last->val;
        }
    }

    cout << score << "\n";

    while (top != nullptr) {
        stackPop(top, len);
    }

    return 0;
}