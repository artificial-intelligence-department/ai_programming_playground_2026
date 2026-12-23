#include <iostream>
#include <cstdio>

using namespace std;

int main(){
    int y, m;
    char code[7], prod_y[2], prod_m[2], exp_t[2];

    printf("Одним рядком введіть код з 6 цифр шістнадцятковим числом(перші 2 цифри - рік виробництва, наступні 2 - місяць виробництва, останні 2 - термін придатності в місяцях): ");

    if(!cin.getline(code, 7)){
        printf("Помилка: неправильний ввід.\n");
        return 0;
    }

    prod_y[0] = code[0];
    prod_y[1] = code[1];
    if(!((prod_y[0] >= '0' && prod_y[0] <= '9') || (prod_y[0] >= 'A' && prod_y[0] <= 'F')) || !((prod_y[1] >= '0' && prod_y[1] <= '9') || (prod_y[1] >= 'A' && prod_y[1] <= 'F'))){
        printf("Помилка: код повинен бути в шістнадцятковій системі числення(0-9, A-F).\n");
        return 0;
    }
    prod_m[0] = code[2];
    prod_m[1] = code[3];
    if(prod_m[0] != '0' || !((prod_m[1] >= '0' && prod_m[1] <= '9') || (prod_m[1] >= 'A' && prod_m[1] <= 'C'))){
        printf("Помилка: код повинен бути в шістнадцятковій системі числення(0-9, A-F).\n");
        return 0;
    }
    exp_t[0] = code[4];
    exp_t[1] = code[5];
    if(!((exp_t[0] >= '0' && exp_t[0] <= '9') || (exp_t[0] >= 'A' && exp_t[0] <= 'F')) || !((exp_t[1] >= '0' && exp_t[1] <= '9') || (exp_t[1] >= 'A' && exp_t[1] <= 'F'))){
        printf("Помилка: код повинен бути в шістнадцятковій системі числення(0-9, A-F).\n");
        return 0;
    }

    printf("Введіть поточний рік: ");
    if(!(cin >> y)){
        printf("Помилка: неправильний ввід.\n");
        return 0;
    }
    if(y < 2000 || y > 2300){
        printf("Помилка: поточний рік повинен бути в межі від 2000 до 2300.\n");
        return 0;
    }

    printf("Введіть поточний місяць: ");
    if(!(cin >> m)){
        printf("Помилка: неправильний ввід.\n");
        return 0;
    }
    if(m < 1 || m > 12){
        printf("Помилка: поточний місяціь повинен бути в межі від 1 до 12.\n");
        return 0;
    }

    int prod_dy, prod_dm, exp_dt, exp_dy, exp_dm, tmp0, tmp1;

    if(prod_y[0] >= '0' && prod_y[0] <= '9') tmp0 = prod_y[0] - '0';
    if(prod_y[0] >= 'A' && prod_y[0] <= 'F') tmp0 = prod_y[0] - 'A' + 10;
    if(prod_y[1] >= '0' && prod_y[1] <= '9') tmp1 = prod_y[1] - '0';
    if(prod_y[1] >= 'A' && prod_y[1] <= 'F') tmp1 = prod_y[1] - 'A' + 10;
    prod_dy = tmp0 * 16 + tmp1;
    if(y < prod_dy){
        printf("Помилка: рік виробництва не може бути більшим за поточний рік.\n");
        return 0;
    }

    if(prod_m[1] >= '0' && prod_m[1] <= '9') tmp1 = prod_m[1] - '0';
    if(prod_m[1] >= 'A' && prod_m[1] <= 'C') tmp1 = prod_m[1] - 'A' + 10;
    prod_dm = tmp1;
    if(y == prod_dy && m > prod_dm){
        printf("Помилка: місяць виробництва в поточному році не може бути більшим за поточний місяць.\n");
        return 0;
    }

    if(exp_t[0] >= '0' && exp_t[0] <= '9') tmp0 = exp_t[0] - '0';
    if(exp_t[0] >= 'A' && exp_t[0] <= 'F') tmp0 = exp_t[0] - 'A' + 10;
    if(exp_t[1] >= '0' && exp_t[1] <= '9') tmp1 = exp_t[1] - '0';
    if(exp_t[1] >= 'A' && exp_t[1] <= 'F') tmp1 = exp_t[1] - 'A' + 10;
    exp_dt = tmp0 * 16 + tmp1;
    exp_dy = prod_dy + exp_dt/12;
    exp_dm = prod_dm + (exp_dt % 12);
    if(exp_dm > 12){
        exp_dy++;
        exp_dm -= 12;
    }

    printf("Дата виробництва: %02d.%d\n", prod_dm, prod_dy+2000);
    printf("Дата закінчення терміну придатності: %02d.%d\n", exp_dm, exp_dy+2000);
    if(exp_dy+2000 > y || (exp_dy+2000 == y && exp_dm >= m)) printf("OK\n");
    else {
        printf("EXPIRED\n");
    }
    switch(prod_dm){
        case 1:{
            printf("WINTER\n");
            break;
        }
        case 2:{
            printf("WINTER\n");
            break;
        }
        case 12:{
            printf("WINTER\n");
            break;
        }
        case 3:{
            printf("SPRING\n");
            break;
        }
        case 4:{
            printf("SPRING\n");
            break;
        }
        case 5:{
            printf("SPRING\n");
            break;
        }
        case 6:{
            printf("SUMMER\n");
            break;
        }
        case 7:{
            printf("SUMMER\n");
            break;
        }
        case 8:{
            printf("SUMMER\n");
            break;
        }
        case 9:{
            printf("AUTUMN\n");
            break;
        }
        case 10:{
            printf("AUTUMN\n");
            break;
        }
        case 11:{
            printf("AUTUMN\n");
            break;
        }
    }
}