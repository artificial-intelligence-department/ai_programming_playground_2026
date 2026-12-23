#include <iostream>

using namespace std;

int dose(int day, int a, int b, int M, int d[]){
    if (day == 1) return a;
    if (day ==2) return b;
    if (d[day]!= 0) return d[day];

    int s=dose(day-1,a,b,M,d)+dose(day-2,a,b,M,d);
    if (s>M) s=M;
    d[day] = s;

    return s;
}
int main(){
    int a, b ,M, n;
    if (!(cin >> a >> b >> M >> n)|| a>M || b>M || a <1 || b <1 || M<1 || M >1000 || 1>n || n >30){
        cout <<"Введене значення виходить за межі або не введене значення"<<endl;
    }

    int d[31]={};
    int sum=0;
    int first=0;

    for (int i=1; i<=n; i++){
        int x = dose(i, a, b , M, d);
        sum += x;

        if (x==M && first ==0){
            first =i;
        }

    }
    cout<<dose(n, a,b, M ,d)<<endl;
    cout << sum << endl;
    cout<< first<<endl;

    return 0;
}