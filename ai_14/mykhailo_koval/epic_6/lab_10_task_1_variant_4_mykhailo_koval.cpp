#include <cstdio>

struct Node {
    int key;
    Node *next;
};

Node *make_node(int n){
    Node *head, *p;
    head = nullptr;
    for(int i = 1; i <= n; i++){
        p = new Node;
        printf("Ведіть значення елемента: ");
        scanf("%d", &(p->key));
        p->next = head;
        head = p;
    }
    return head;
}

void print(Node *head){
    if(head == nullptr){
        printf("Список пустий\n");
        return;
    }

    for(Node *p = head; p != nullptr; p = p->next){
        printf("%d ", p->key);
    }
    printf("\n");
}

Node *erase(Node *head, int element){
    if(head == nullptr) {
        return nullptr;
    }
    if(element == 1){
        Node *temp = head;
        head = head->next;
        delete temp;
        return head;
    } else if(element > 1){
        Node *before = head;
        for(int i = 1; i < element - 1 && before != nullptr; i++){
            before = before->next;
        }
        if(before != nullptr && before->next != nullptr){
            Node *temp = before->next;
            before->next = temp->next;
            delete temp;
        }
    }
    return head;
}

Node *add(Node *head, int place, int k) {
    printf("Введіть %d нових елементів: ", k);
    if (place == 1) {
        Node *curr = nullptr;
        for (int i = 0; i < k; i++) {
            Node *newN = new Node;
            scanf("%d", &(newN->key));
            if (i == 0) {
                newN->next = head;
                head = newN;
                curr = newN;
            } else {
                newN->next = curr->next;
                curr->next = newN;
                curr = newN;
            }
        }
    } else if (place > 1) {
        Node *before = head;
        for (int i = 1; i < place - 1 && before != nullptr; i++) {
            before = before->next;
        }
        if (before != nullptr) {
            for (int i = 0; i < k; i++) {
                Node *newN = new Node;
                scanf("%d", &(newN->key));

                newN->next = before->next;
                before->next = newN;
                before = newN;
            }
        }
    }
    return head;
}

Node *terminate(Node *head){
    Node *p = head;
    while(p != nullptr){
        Node *to_delete = head;
        head = head->next;
        delete to_delete;
        p = head;
    }
    return head;
}

int main(){
    int n;
    printf("Введіть кількість елементів: ");
    scanf("%d", &n);
    Node *head = make_node(n);
    print(head);

    int element;
    printf("Введіть індекс елемента для видалення: ");
    scanf("%d", &element);
    head = erase(head, element);
    print(head);

    int k, place;
    printf("Введіть кількість елементів і з якого номеру їх додавати: ");
    scanf("%d %d", &k, &place);
    head = add(head, place, k);
    print(head);

    head = terminate(head);
    printf("Видалення\n");
    print(head);
    return 0;
}