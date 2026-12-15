#include <iostream>

using namespace std;

void found ( int a[], int &m ){
m = a[0];
for (int i = 0 ; i < 3 ;  i ++){
if (a[i] < m ){
    m = a[i];

}

}

}
int main(){
    int n ; 
    int cina[5000];
    int a[3];
    cin>>n;
    for (int  i = 0 ; i< n ; i++){
        cin>>cina[n];
    }
int sum=0 ;
int i = 0 ;
int m = 0 ;

for ( int k =0 ; k < n ; k++)
{
    a[i] = cina[k];
    i++;
if ( i == 2 ){
     found (a,  m  );
     sum +=m ;
     i = 0 ; 
    }
    //ідея була брати в масив по три числа шукати серед них найменше потом рахувати суму найменших 
    //також далі хотів переписувати масив те шо найменше просто обнулити і в кінці знайти суму всього  
}
cout<<sum;
}