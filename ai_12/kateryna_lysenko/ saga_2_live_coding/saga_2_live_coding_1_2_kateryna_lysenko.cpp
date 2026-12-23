#include <iostream>
using namespace std;

int a, b , M , n;
int m[31]={0};
int countDoza( int days, int a, int b, int M) {
    if ( days == 1) 
    return (a > M) ? M : a;
    if ( days == 2) 
    return (b > M) ? M : b;
   

    int p1 = countDoza(days -  1, a, b , M);
    int p2 = countDoza(days - 2, a, b, M);
    int sum = p1 + p2;
     if ( M > sum) 
        sum = M;
        m[days]= sum;
        return sum;

}
    int main() {
    if ( !( cin >> a >> b >> M >> n)) {
        cout << " Ви не ввели дані!" << endl;
        return 0;
    }
    if ( a < 1 || b < 1 || b > 1000 || n < 1 || n > 30 || M < 1 ||  M < b || M < a|| M > 1000) {
        cout << "Введено некорекні дані!" << endl;
        return 0;
    }


     int overall = 0;
     int firstDay = 0;
     int lastDoza = 0;
   for (int days = 1; days <= n; days++) {
    int current = countDoza(days, a , b , M);
    overall += current;
    lastDoza = current;
   if ( current == M && firstDay == 0) 
   firstDay = days; 
}
   cout << lastDoza << endl;
   cout << overall << endl;
   cout << firstDay << endl;

   return 0;

}