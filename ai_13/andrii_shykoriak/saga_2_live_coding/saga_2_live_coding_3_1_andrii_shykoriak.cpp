#include <iostream>
#include <cctype>
int to_sixteen(int number){
    int sum =0;
    while(number > 0){
        sum += number % 16;
        number /= 16;
    }
    return sum;
}


int main(){
    int w,p;
    if(scanf("%d %d",&w,&p) != 2){
        printf("ERROR");
        return 0;
    }

    unsigned long long cost = (w*p) / 1000;
    printf("%04X %04X %06llX\n",w,p,cost);
    int total_sum = (to_sixteen(w) + to_sixteen(p) + to_sixteen(cost)) % 16;
    printf("%X\n",total_sum);
    int type = 0;
    if(w <= 19999){
        type = 1;
    }
    else if(w <= 39999){
        type = 2;
    }
    else{
        type = 3;
    }
    switch (type)
    {
    case 1:
        printf("BAG");
        break;
    case 2:
        printf("BOX");
        break;
    case 3:
        printf("CRATE");
        break;
    
    default:
        break;
    }
    // if(w <= 19999){
        
    // }
    // else if(w <= 39999){
    //     printf("BOX");
    // }
    // else{
    //     printf("CRATE");
    // }
    return 0;
}