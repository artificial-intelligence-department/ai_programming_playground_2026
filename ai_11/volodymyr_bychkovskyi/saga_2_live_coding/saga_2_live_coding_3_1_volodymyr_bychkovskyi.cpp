#include <cstdio>

int dil(int a, int b){
   
    int sum = 0;
    do{
        sum += (a%b);
        a /= b;
    }while(a>0);
    return sum;
}

int main(){
    int w = 0;
    int p = 0;
    printf("Введіть вагу в грамах: ");
    if(!scanf("%d", &w)||w<1||w>65535) return 0;
    printf("Введіть ціну в копійках: ");
    if(!scanf("%d", &p)||p<1||p>65535) return 0;

    long long cost = (w*p)/1000;

    int sum_W = dil(w, 16);
    int sum_P = dil(p, 16);
    int sum_Cost = dil(cost, 16);

    int total = sum_P+sum_W+sum_Cost;
    int final = dil(total, 16);
    

    printf("\n%04X", w);
    printf(" %04X", p);
    printf(" %06llX\n", cost);
    printf("%X\n", final);
    int choise= 0;
    if(w>19999&& w<40000){
        choise = 1;
    }
    else if(w>39999){
       choise = 2;
    }
    else
    {
        choise = 0;
    }
    switch (choise)
    {
    case 0:printf("BAG"); break;
    case 1:printf("BOX"); break;
    case 2:printf("CRATE"); break;
    default:printf("Помилка");break;
    
    }
    printf("\n");
}