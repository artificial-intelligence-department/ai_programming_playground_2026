#include <iostream>

using namespace std;

int getDose(int day, int a, int b, int M, int doses[]){
    if(day == 1) return a;
    if(day == 2) return b;
    if (doses[day] != -1) return doses[day];
    int sum = getDose(day - 1, a, b, M, doses) + getDose(day - 2, a, b, M, doses);
    if(sum > M) sum = M;
    doses[day] = sum;
    return sum;
}

int main(){
    int a, b, M, n;
    if(!(cin >> a >> b >> M >>n)) return 0;
    if(a < 1 || b < 1 || M < 1 || n < 1|| a > M || b > M || n > 30)return 0;
    int doses[35];
    for(int i = 0; i < 35; i++) doses[i] = -1;
    int total = 0;
    int firstDay = 0;
    for (int i = 1; i <= n; i++){
        int dose = getDose(i, a, b, M, doses);
        total += dose;
        if(dose == M && firstDay == 0) firstDay = i;
    }

    cout << getDose(n, a, b, M, doses) << "\n";
    cout << total << "\n";
    cout << firstDay << "\n";
    return 0;
}