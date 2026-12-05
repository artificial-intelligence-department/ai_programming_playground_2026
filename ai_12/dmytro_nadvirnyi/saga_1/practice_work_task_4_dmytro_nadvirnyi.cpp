#include <iostream>
using namespace std;
int main(){

    const int maks=60000; // цілочисельна константа: максимум n, щоб сума поміщалась в int
    int n,suma=0,i=1; // цілочисельні змінні: кількість доданків, сума, лічильник

    do { // цикл do while: повторює введення, поки n не коректне
        cout<<"Vvedit n (1.."<<maks<<"): ";
        cin>>n;
    } while (n<1 || n>maks) ;
    
    while (i<=n) { // цикл while: додає числа від 1 до n
        suma+=i;
        i++;
    }
    cout<<"Suma pershykh "<<n<<" naturalnykh chysel: "<<suma<<endl;
    return 0;
}