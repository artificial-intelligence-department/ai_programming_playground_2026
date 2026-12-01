/*
Задача: Яблука
Карпінський Віталій
ШІ-14
*/
#include <iostream>

using namespace std;

struct heap {
    long long apples;
    long long price;
    long long bestPrice;
};

class AppleShop {
    private: 
        int n;
        long long b;
        heap heaps[2001];

    public:
        void read() {
            cin >> n;
            for (int i = 0; i < n; i++) {
                cin >> heaps[i].apples;
            }

            cin >> b;
            for (int i = 0; i < n; i++) {
                cin >> heaps[i].price;
                heaps[i].bestPrice = heaps[i].price;
            }
        }

        long long findMin() {
            long long min = 0;
            for (int i = 0; i < n; i++) {
                min += heaps[i].apples * heaps[i].bestPrice;
            }
            for (int k = 1; k < n; k++) {
                long long costCur = 0;
                    for (int i = 0; i < n; i++) {
                        int pos = (i + k) % n;
                        if (heaps[pos].price < heaps[i].bestPrice) {
                            heaps[i].bestPrice = heaps[pos].price;
                        }
                        costCur += heaps[i].apples * heaps[i].bestPrice;
                    }
                costCur += k * b;
                if (costCur < min) {
                    min = costCur;
                }
            }
            return min;
            
        }
};

int main() {
    AppleShop shop;
    shop.read();
    long long answ = shop.findMin();
    cout << answ;
    
    return 0;
}