#include <iostream>
using namespace std;

int main(){
    char h[6];
    int y;
    int m;

for (int i = 0; i < 6; i++){
    cin >> h[i];
}
cin >> y >> m;

char p1[2];
char p2[2];
char p3[2];

p1[0] = h[0]; p1[1] = h[1];
p2[0] = h[2]; p2[1] = h[3];
p3[0] = h[4]; p3[1] = h[5];


int yearV;
if (p1[1] == 'A'){
    yearV = 10;
} else if (p1[1] == 'B'){
     yearV = 11;
} else if (p1[1] == 'C'){
     yearV = 12;  
} else if (p1[1] == 'D'){
     yearV = 13;
     
} else if (p1[1] == 'E'){
     yearV = 14;
     
} else if (p1[1] == 'F'){
     yearV = 15;
}else {
    yearV = p1[1] - '0';
}


yearV = yearV + (16 * (p1[0] - '0')) + 2000;


int mV;

if (p2[1] == 'A'){
     mV = 10;
} else if (p2[1] == 'B'){
     mV = 11;
} else if (p2[1] == 'C'){
      mV = 12;
}  else {
    mV = 10 * (p2[0] - '0') + (p2[1] - '0');
}

if (mV < 10){
    cout << "0";
}

cout << mV << "." << yearV << endl;

int mE;
if (p3[1] == 'A'){
    mE = 10;
} else if (p3[1] == 'B'){
    mE = 11;
} else if (p3[1] == 'C'){
     mE = 12;
}  else {
    mE = 10 * (p3[0] - '0') + (p3[1] - '0');
}

int EndM = mE + (mV * (yearV - 2000));
int EndY = ((mE + mV) / 12) + yearV;
EndM = ((mE + mV) % 12);

if (EndM < 10){
    cout << "0";
}

cout << EndM << "." << EndY << endl;
int compV = m + (y* 12);
int compE = EndM + (EndY * 12);

if (compV <= compE){
    cout << "OK";
} else {
    cout << "EXPIRED";
}

cout << endl;

int choice = 0;
if (mV == 12 || mV == 1 || mV == 2){
    choice = 1;
} else if (mV == 3 || mV == 4 || mV == 5){
    choice = 2;
} else if (mV == 6 || mV == 7 || mV == 8){
    choice = 3;
} else if (mV == 9 || mV == 10 || mV == 11){
    choice = 4;
} 

switch (choice){
    case 1:
        cout << "WINTER";
        break;
    case 2:
        cout << "SPRING";
        break;
    case 3:
        cout << "SUMMER";
        break;
    case 4:
        cout << "AUTUMN";
        break;
}
return 0;
}