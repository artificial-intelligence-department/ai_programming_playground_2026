#include <iostream>
#include <cmath>
using namespace std;

struct Node {
    int sec_id;
    struct Node *next;
};

struct lqueue {
    size_t size;
    Node *head;
    Node *tail;
};

lqueue *create()
{
    lqueue *list = new lqueue;
    list->size = 0;
    list->head = nullptr;
    list->tail = nullptr;
    return list;
}

struct Point {
    int x, y, z;
    bool operator<(const Point &o) const {
        if (x != o.x) return x < o.x;
        if (y != o.y) return y < o.y;
        if (z != o.z) return z < o.z;
        return false;
    }
    bool operator==(const Point &o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    bool operator<=(const Point &o) const {
        if (x != o.x) return x <= o.x;
        if (y != o.y) return y <= o.y;
        if (z != o.z) return z <= o.z;
        return true;
    }
};

struct Edge {
    Point p1, p2;
    int sec_id;
    bool operator<(const Edge &o) const {
        if (!(p1 == o.p1)) return p1 < o.p1;
        if (!(p2 == o.p2)) return p2 < o.p2;
        return sec_id < o.sec_id;
    }
};

void enqueue(lqueue &q, int id)
{   
    Node *node = new Node;
    node->sec_id = id;
    node->next = nullptr;
    if (q.head == nullptr){
        q.head = node;
    } else if (q.head != nullptr){
        q.tail->next = node;
    }
    q.tail = node;
    q.size++;
}

int dequeue(lqueue &q)
{
    Node *temp = q.head;
    int id = temp->sec_id;
    q.head = temp->next;
    delete temp;
    if (q.head == nullptr){
        q.tail = nullptr;
    }
    q.size--;
    return id;
}

void mergeSort(Edge *a, Edge *temp, int left, int right)
{
    if (left >= right) return;

    int mid = left + (right - left)/2;
    mergeSort(a, temp, left, mid);
    mergeSort(a, temp, mid+1, right);

    int i = left;
    int j = mid+1;
    int k = left;

    while (i <= mid && j <= right){
        if (a[i] < a[j]){
            temp[k++] = a[i++];
        } else {
            temp[k++] = a[j++];
        }
    }

    while (i <= mid){
        temp[k++] = a[i++];
    }
    while (j <= right){
        temp[k++] = a[j++];
    }
    for (int i = left; i <= right; i++){
        a[i] = temp[i];
    }
}

lqueue sec[35005] = {0};
Edge edges[105005] = {0};
int dist[35005] = {0};
Edge temp[105005] = {0};

int main()
{
    int n;
    cin >> n;
    int i;
    int j;
    cin >> i;
    cin >> j;
    i--;
    j--;
    if (i == j){
        cout << 0 << endl;
        return 0;
    }
    int count = 0;
    for (int k = 0; k < n; k++){
        Point pos[3];
        for (int q = 0; q < 3; q++){
            double x;
            double y;
            double z;
            cin >> x >> y >> z;
            pos[q].x = (int)round(x*1000.0);
            pos[q].y = (int)round(y*1000.0);
            pos[q].z = (int)round(z*1000.0);
        }
        int pairs[3][2] = {{0, 1}, {1, 2}, {0, 2}};
        for (int e = 0; e < 3; ++e){
            Point a = pos[pairs[e][0]];
            Point b = pos[pairs[e][1]];
            if (b < a) swap(a, b);
            edges[count++] = {a, b, k};
        }
        dist[k] = -1;
    }
    mergeSort(edges, temp, 0, count-1);
    for (int k = 0; k < count;){
        int next_ind = k + 1;
        while (next_ind < count && edges[k].p1 == edges[next_ind].p1 && edges[k].p2 == edges[next_ind].p2){
            next_ind++;
        }
        for (int a = k; a <  next_ind; ++a){
            for (int b = a+1; b < next_ind; ++b){
                int u = edges[a].sec_id;
                int v = edges[b].sec_id;
                if (u != v){
                    enqueue(sec[u], v);
                    enqueue(sec[v], u);
                }
            }
        }
        k = next_ind;
    }

    lqueue *q = create();
    dist[i] = 0;
    enqueue(*q, i);
    while (q->size > 0){
        int curr = dequeue(*q);
        if (curr == j){
            cout << dist[curr] << endl;
            return 0;
        }
        for (Node *nei = sec[curr].head; nei != nullptr; nei = nei->next){
            int next = nei->sec_id;
            if (dist[next] == -1){
                dist[next] = dist[curr]+1;
                enqueue(*q, next);
            }
        }
    }
    cout << -1 << endl;
    return 0;
}