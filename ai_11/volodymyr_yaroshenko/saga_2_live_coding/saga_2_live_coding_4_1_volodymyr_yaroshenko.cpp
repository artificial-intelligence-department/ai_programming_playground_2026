#include <iostream>
#include <cmath>
using namespace std;

int main() {
    int w;
    unsigned int d;
    int sum = 0;
    scanf("%x", &d);
    if(!(scanf("%d", &w))) {
        printf("Введіть числове значення!\n");
        return 1;
    }
    if(w < 1 || w > 1000) {
        printf("Вага має бути в межаї від 1 до 1000");
        return 1;
    }   
    int low = d / 65536;
    int hight = d % 65536;
    int obl_low = low / 1000;
    int obl_hight = hight / 1000;
    int zone = abs((hight -low)) / 1000;
    switch(zone) {
        case 0:
        sum += 3000;
        break;
        case 1:
        sum += 5000;
        break;
        case 2:
        sum += 8000;
        break;
        case 3:
        sum += 8000;
        break;
        default:
        sum += 12000;
        break;
    }
    sum += w * 200;
    if(obl_hight != obl_low) {
        sum += 1500;
    }
    printf("%d %d\n", low , hight);
    printf("%d\n", zone);
    printf("%d\n", sum);
    return 0;
}