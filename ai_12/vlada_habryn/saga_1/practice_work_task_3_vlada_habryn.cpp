#include <iostream>
#include <cmath>
using namespace std;

int main(){
    cout<<"Converting a number to monetary format"<<endl;
    // Критерій 2: float для збереження дробової грошової суми
    float money;
    // Критерій 1: int для збереження цілої кількості гривень та копійок
    int uah;
    int kop;
    cin>>money;
    int totalKop = round (money*100); 
    uah = totalKop/100;
    kop = totalKop%100;
    cout<<money<<" UAH = "<<uah<<" UAH "<<kop<<" kop."<<endl;
    cout<<"Calculation of washer production"<<endl;
    int kol, shift, day, month;
    cin>>kol;
    // Критерій 4: цілочисельні константи для незмінних умов роботи верстата
    const int hours = 8;
    const int maintenance = 1;
    const int shifts = 2;
    const int days = 30;
    const int weekends = 4;
    shift = kol*(hours - maintenance);
    day = shift*shifts;
    month = day*(days - weekends);
    cout<<"Washers per shift: "<<shift<<endl;
    cout<<"Washers per day: "<<day<<endl;
    cout<<"Washers per month: "<<month<<endl;
    
    return 0;
}
