#include <iostream>
using namespace std;

// Критерій 16: своя структура даних, голоси та місця партії
struct Party{
    long long votes;
    long long seats;
};

// Критерій 12: рекурсивна функція, алгоритм Евкліда для НСД
long long nsd(long long a, long long b){
    if(b == 0){
        return a;
    }
    return nsd(b, a % b);
}

int main(){
    int n;
    if(!(cin >> n) || n <= 0){
        return 0;
    }

    Party *parties = new Party[n];
    for(int i = 0; i < n; i++){
        if(!(cin >> parties[i].votes) || parties[i].votes <= 0){
            delete[] parties;
            return 0;
        }
        parties[i].seats = 0;
    }

    long long g = parties[0].votes;
    for(int i = 1; i < n; i++){
        g = nsd(g, parties[i].votes);
    }

    long long totalSeats = 0;
    for(int i = 0; i < n; i++){
        parties[i].seats = parties[i].votes / g;
        totalSeats += parties[i].seats;
    }

    cout << totalSeats << '\n';
    delete[] parties;
    return 0;
}
