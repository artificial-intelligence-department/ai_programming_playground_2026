/*lab 10 v18
Остап Пилииець ШІ-12*/
#include <cstdio>

struct Node {
    char *key;
    Node *next, *prev;
};

const int keySize = 256;

bool readLine(const char *prompt, char (&line)[keySize]) {
    while (true) {
        printf("%s", prompt);
        int length = 0;
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            if (length < keySize) line[length] = static_cast<char>(ch);
            if (length <= keySize) length++;
        }
        if (length == 0 && ch == EOF) return false;
        if (length > 0 && length <= keySize && line[length - 1] == '\r') length--;
        if (length < keySize) {
            line[length] = '\0';
            return true;
        }
        printf("Рядок задовгий. Максимум %d байтів.\n", keySize - 1);
    }
}

bool readCount(const char *prompt, int &count) {
    const int maxInt = 999999;
    char line[keySize];
    while (readLine(prompt, line)) {
        int i = 0;
        while (line[i] == ' ' || line[i] == '\t') i++;
        bool negative = line[i] == '-';
        if (line[i] == '+' || negative) i++;

        int start = i;
        int value = 0;
        while (line[i] >= '0' && line[i] <= '9') {
            int digit = line[i] - '0';
            if (value > (maxInt - digit) / 10) break;
            value = value * 10 + digit;
            i++;
        }
        bool hasDigits = i > start;
        while (line[i] == ' ' || line[i] == '\t') i++;
        if (hasDigits && line[i] == '\0' && (!negative || value == 0)) {
            count = value;
            return true;
        }
        printf("Введіть ціле невід'ємне число.\n");
    }
    return false;
}

bool readKey(const char *prompt, char (&key)[keySize]) {
    while (readLine(prompt, key)) {
        int i = 0;
        while (key[i] == ' ' || key[i] == '\t') i++;
        if (key[i] != '\0') return true;
        printf("Введіть непорожній ключ.\n");
    }
    return false;
}

Node *makeNode(const char *key, Node *next, Node *prev) {
    int length = 0;
    while (key[length] != '\0') length++;

    char *copy = new char[length + 1];
    for (int i = 0; i <= length; i++) copy[i] = key[i];
    return new Node{copy, next, prev};
}

bool Cin(Node *&first, Node *&last) {
    int n;
    if (!readCount("Кількість початкових елементів: ", n)) return false;

    char key[keySize];
    for (int i = 0; i < n; i++) {
        if (!readKey("Введіть ключ: ", key)) return false;
        Node *node = makeNode(key, nullptr, last);
        if (last != nullptr) last->next = node;
        else first = node;
        last = node;
    }
    return true;
}

void addFirst(Node *&first, Node *&last, const char *key) {
    Node *node = makeNode(key, first, nullptr);
    if (first != nullptr) first->prev = node;
    else last = node;
    first = node;
}

void Cout(const Node *first, const char *text) {
    printf("%s", text);
    if (first == nullptr) {
        printf("Список порожній.\n");
        return;
    }
    for (const Node *node = first; node != nullptr; node = node->next) {
        printf("[%s]%s", node->key, node->next != nullptr ? " <-> " : "\n");
    }
}

bool sameKey(const char *left, const char *right) {
    while (*left == *right && *left != '\0') {
        left++;
        right++;
    }
    return *left == *right;
}

bool deleteByKey(Node *&first, Node *&last, const char *key) {
    Node *node = first;
    while (node != nullptr && !sameKey(node->key, key)) node = node->next;
    if (node == nullptr) return false;

    if (node->prev != nullptr) node->prev->next = node->next;
    else first = node->next;

    if (node->next != nullptr) node->next->prev = node->prev;
    else last = node->prev;

    delete[] node->key;
    delete node;
    return true;
}

void del(Node *&first, Node *&last) {
    while (first != nullptr) {
        Node *node = first;
        first = node->next;
        delete[] node->key;
        delete node;
    }
    last = nullptr;
}

void res(Node *&first, Node *&last) {
    char key[keySize];
    if (first != nullptr) {
        if (!readKey("Ключ для видалення: ", key)) return;
        if (deleteByKey(first, last, key)) Cout(first, "Список після видалення: ");
        else printf("Ключ [%s] не знайдено.\n", key);
    }

    int k;
    if (!readCount("Кількість нових елементів k: ", k)) return;
    for (int i = 0; i < k; i++) {
        if (!readKey("Введіть новий ключ: ", key)) return;
        addFirst(first, last, key);
        Cout(first, "Список після додавання: ");
    }
}

int main() {
    Node *first = nullptr, *last = nullptr;
    if (Cin(first, last)) {
        Cout(first, "Початковий список: ");
        res(first, last);
    }
    del(first, last);
    return 0;
}