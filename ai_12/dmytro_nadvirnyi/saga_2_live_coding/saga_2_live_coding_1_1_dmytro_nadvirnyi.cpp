/*git add saga_1_live_coding
git commit -m "Saga 1 - live coding - Dmytro Nadvirnyi"
git push -u origin saga_1_live_coding_dmytro_nadvirnyi*/

#include <iostream>
#include <cstdio>
using namespace std;

int main(){
    int code, curyear, curmonth;
    int year=2000+code/65536;
    int term= code/256%256;
    int month= code%256;
    int end= year*12+ month-1+term;
    int endyear= end/12;
    int endmonth= end%12+1;
    do{ cin>>hex>>code>>dec>>curyear>>curmonth;
        month=code%256;
    }  while(code<0||code>0xFFFFFF ||month<1||month> 12|| curyear< 2000||curyear> 2300|| curmonth<1|| curmonth>12);
    



    printf("%02d.%d\n", month, year);

    printf("%02d.%d\n", endmonth, endyear);

    if(curyear*12+curmonth-1<= end){cout<<"OK\n";}
    else{cout<<"EXPIRED\n";}

    switch (month)
    {
        case 12:
        case 1:
        case 2:
        cout<<"WINTER";
        break;

        case 3:
        case 4:
        case 5:
        cout<<"SPRING";
        break;

        case 6:
        case 7:
        case 8:
        cout<<"SUMMER";
        break;

        default:

        cout<<"AUTUMN";
        break;
    

    }
    cout<<"\n";

    return 0;
}

