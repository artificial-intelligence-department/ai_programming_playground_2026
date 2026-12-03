#include <iostream>

using namespace std;

struct Basket
{
    long long apples;
    long long price;
    long long bestPrice;
    Basket* next;
};

Basket* createRing(int n)
{
    Basket* head = nullptr;
    Basket* tail = nullptr;

    for (int i = 0; i < n; i++)
    {
        Basket* node = new Basket{0, 0, 0, nullptr};
        if (head == nullptr)
        {
            head = node;
            tail = node;
        }
        else
        {
            tail->next = node;
            tail = node;
        }
    }

    if (tail != nullptr)
    {
        tail->next = head;
    }

    return head;
}

void destroyRing(Basket*& head, int n)
{
    for (int i = 0; i < n; i++)
    {
        Basket* temp = head;
        head = head->next;
        delete temp;
    }
    head = nullptr;
}

int main()
{
    int n;
    cin >> n;

    Basket* head = createRing(n);

    Basket* cur = head;
    for (int i = 0; i < n; i++)
    {
        cin >> cur->apples;
        cur = cur->next;
    }

    long long b;
    cin >> b;

    cur = head;
    for (int i = 0; i < n; i++)
    {
        cin >> cur->price;
        cur->bestPrice = cur->price;
        cur = cur->next;
    }

    long long ans = -1;
    Basket* lookahead = head->next;

    for (int shifts = 0; shifts < n; shifts++)
    {
        long long total = shifts * b;
        Basket* p = head;

        for (int i = 0; i < n; i++)
        {
            total += p->apples * p->bestPrice;
            p = p->next;
        }

        if (ans == -1 || total < ans)
        {
            ans = total;
        }

        Basket* basketNode = head;
        Basket* priceNode = lookahead;

        for (int i = 0; i < n; i++)
        {
            if (priceNode->price < basketNode->bestPrice)
            {
                basketNode->bestPrice = priceNode->price;
            }
            basketNode = basketNode->next;
            priceNode = priceNode->next;
        }

        lookahead = lookahead->next;
    }

    cout << ans << '\n';

    destroyRing(head, n);
    return 0;
}