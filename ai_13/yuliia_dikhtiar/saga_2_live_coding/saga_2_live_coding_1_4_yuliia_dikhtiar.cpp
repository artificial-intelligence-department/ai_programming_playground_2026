#include <cstdio>
#include <cstring>

struct Prescription {
    char name[21];
    int qty;
};

struct Deque {
    Prescription data[2005];
    int left_idx;
    int right_idx;
};

struct Pharmacy {
    Deque queue;
    int issued_count;
};

void init_pharmacy(Pharmacy& p) {
    int middle = 1000;
    p.queue.left_idx = middle;
    p.queue.right_idx = middle - 1;
    p.issued_count = 0;
}

bool empty (Pharmacy& p) {
    return p.queue.left_idx > p.queue.right_idx;
}

void add_back(Pharmacy& p, const char* name, int qty) {
    p.queue.right_idx++;
    strcpy(p.queue.data[p.queue.right_idx].name, name);
    p.queue.data[p.queue.right_idx].qty = qty;
}

void add_front(Pharmacy& p, const char* name, int qty) {
    p.queue.left_idx--;
    strcpy(p.queue.data[p.queue.left_idx].name, name);
    p.queue.data[p.queue.left_idx].qty = qty;
}

void give_prescription(Pharmacy& p) {
    if (empty(p)) {
        printf("EMPTY\n");
    }
    else {
        Prescription item = p.queue.data[p.queue.left_idx];
        p.queue.left_idx++;
        p.issued_count++;
        printf("%s %d\n", item.name, item.qty);
    }
}

void stat (Pharmacy& p) {
    int waiting = 0;
    if(!empty(p)) {
        waiting = p.queue.right_idx - p.queue.left_idx + 1;
    }
    printf("%d %d\n", p.issued_count, waiting);
}

void print (Pharmacy& p) {
    if (empty(p)) {
        printf("EMPTY\n");
    }
    else {
        for (int i = p.queue.left_idx; i <= p.queue.right_idx; i++) {
            printf("%s %d\n", p.queue.data[i].name, p.queue.data[i].qty);
        }
    }
}

int main () {
    int n;
    if (scanf("%d", &n) != 1) {
        return 1;
    }

    if (n < 1 || n > 1000) {
        return 1;
    }

    Pharmacy pharmacy;
    init_pharmacy(pharmacy);

    for (int i = 0; i < n; i++) {
        char c[10]; 
        if (scanf("%s", c) != 1) {
            return 1;
        }

        if (strcmp(c, "ADD") == 0) {
            char name[21];
            int qty;
            if (scanf("%s %d", name, &qty) != 2) {
                return 1;
            }
            add_back(pharmacy, name, qty);
        }

        else if (strcmp(c, "URGENT") == 0) {
            char name[21];
            int qty;
            if (scanf("%s %d", name, &qty) != 2) {
                return 1;
            }
            add_front(pharmacy, name, qty);
        }

        else if (strcmp(c, "GIVE") == 0) {
            give_prescription(pharmacy);
        }
        else if (strcmp(c, "STAT") == 0) {
            stat(pharmacy);
        }
        else if (strcmp(c, "PRINT") == 0) {
            print(pharmacy);
        }
        else {
            return 1;
        }
    }

    return 0;
}