#include <iostream>
using namespace std;

void find(int *p, int m, int* &max, int* &min, int &j, int &d, int &count){
int *t = p;
max = p;
min = p;
for(int i =0; i < m; i++){

if(*t >= *max){ 
max = t;
d = i+1;}

if(t != p || *t==*min) count++;
if(*t < *min){ 
min = t;
j = i+1;
count = 1;}

t++;
}
return;
}



int main(){
int n;
cin >> n;
if(n<1 || n>1000) {
    printf("Помилка: некоректний ввід");
    return 1;
}

int *ptr = new int[n];
int *temp = ptr;
for(int i = 0; i < n; i++){
cin >> *temp;
if(*temp<1 || *temp>1000) {
    printf("Помилка: некоректний ввід");
    return 1;
}
temp ++;
}



int *maximum = ptr;
int *minimum = ptr;
int i = 1;
int k = 1;
int c = 1;
find(ptr, n, maximum, minimum, i, k, c);
printf("%d %d\n",*minimum, i);
printf("%d %d\n",*maximum, k);
printf("%d\n",c);

bool minus = 0;
int iteration = (k - i)/2;
if (iteration < 0) {
iteration *= -1;
minus = 1; }
int tempp;  
for(int j = 0; j < iteration + 1; j++){
    tempp = *(ptr + i - 1);
    *(ptr + i - 1) = *(ptr + k - 1);
    *(ptr + k - 1) = tempp;
    if(minus){
    i--;
    k++;}
    else{
    i++;
    k--;}
}

temp = ptr;
for(int i = 0; i < n; i++){
printf("%d ",*temp);
temp ++;
}


delete ptr;
return 0;}