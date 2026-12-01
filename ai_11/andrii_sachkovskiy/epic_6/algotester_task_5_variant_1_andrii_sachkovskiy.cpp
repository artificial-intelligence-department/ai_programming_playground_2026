/*
 * Задача: algotester_task_5_variant_1
 * Автор: Сачковський Андрій
 * Група: AI-11
 */
//суть завдання розписати число в двійковій системі числення вести кількість заклинання 1 заклинання це кординати на пертині кординат 
//перемикається світло точніше 0 стають 1 і навпаки визначити яке ми отримуємо число після цих заклинань 
#include <iostream>

using namespace std;

int main(){
    //користовач водить дані 
unsigned long long n;
    cin>>n;
    int q;
    cin>>q;
int X[1000];
int Y[1000];
int S [8][8] = {0};

    for (int i = 0 ; i <q; i ++){
cin>>X[i]>>Y[i];
}

//переводжу число в двійкову систему   
for(int i =0 ; i < 8; i ++ ){
for ( int j =0 ; j< 8; j++ ){
    int z  = n % 2 ;

if ( z == 1 )
{
    S[i][j] = 1;  
}
else if ( z == 0 )
S[i][j] = 0;

n = n / 2;
}   
}
//міняю світло в рядках 
for(int i =0 ; i <q ; i ++){
    for(int j = 0 ; j < 8 ; j ++)
    if (S[X[i]-1][j] == 0 ){
            S[X[i]-1][j] = 1;
    }
          else  if     (S[X[i]-1][j] == 1 ){
    S[X[i]-1][j] = 0; 
            }
    
     for (int k = 0; k < 8; k++) {
        if (k == X[i]-1) continue;   // перетин уже перемкнули 
        if (S[k][Y[i]-1] == 0) {
            S[k][Y[i]-1] = 1;
        }
        else if (S[k][Y[i]-1] == 1) {
            S[k][Y[i]-1] = 0;
        }
    }
}
//переводжу  в звичайне число через суму степені двійки

    unsigned long long suma = 0 ;
    unsigned long long cina = 1 ;
    for(int i =0 ; i < 8; i ++ ){
        for ( int j =0 ; j< 8; j++ ){
            if (S[i][j] == 1){
                suma = suma + cina;
            }
            cina = cina * 2;
        }
    }

    cout<<suma;


}