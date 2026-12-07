#include <iostream>

using namespace std;

struct Node {
    int cost;
    int cap;
    Node *next = nullptr;
};

void show(Node*head, int buckets){
    Node *cur = head;
    int t1 = cur->cap, t2;
    for(int i=0;i<buckets;i++){
        t2 = cur->next->cap;
        cur->next->cap = t1;
        t1 = t2;
        cur = cur->next;
    }
}

long long lowestPrice(Node *head, int buckets, long long showPrice){   
    long long min_sum = 0;                                             
    Node *cur = head;
    long long *min = new long long[buckets];                           
    for(int i=0;i<buckets;i++){
        min[i] = (long long)cur->cap*cur->cost;                        
        cur = cur->next;
        min_sum += min[i];
    }
    for(int j=0;j<buckets;j++){
        show(head, buckets);
        cur = head;
        long long t_sum = 0;                                          
        for(int i=0;i<buckets;i++){
            int g = (i - (j+1) + buckets) % buckets;                   
            long long val = (long long)cur->cap*cur->cost;            
            if(val < min[g]) min[g] = val;                             
            t_sum += min[g];                                           
            cur = cur->next;
        }
        t_sum += showPrice*(j+1);
        if(t_sum < min_sum) min_sum = t_sum;
    }
    delete[] min;
    return min_sum;
}

void freeList(Node *&head, int buckets){
    for(int i=0;i<buckets;i++){
        Node *cur = head;
        head = head->next;
        delete cur;
    }
    return;
}


int main(){
    Node *head = nullptr;   
    Node *tail = nullptr;
    int buckets;
    cin >> buckets;
    head = new Node, tail = head;
    cin >> head->cap;
    for(int i=1;i<buckets;i++){
        tail->next = new Node;
        tail = tail->next;
        cin >> tail->cap;
    }
    tail->next = head;
    long long showPrice;
    cin >> showPrice;
    Node *cur = head;
    for(int i=0;i<buckets;i++){
        cin >> cur->cost;
        cur = cur->next;
    }
    cout << lowestPrice(head, buckets, showPrice);
    freeList(head, buckets);
}