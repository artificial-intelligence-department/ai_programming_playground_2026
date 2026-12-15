#include <iostream>

using namespace std;

enum class ProductStatus{WITHOUT_GLUTEN, WITHOUT_LACT, VEGAN,  ORGANIC};

int main (){
    int m,f;
    if(!(cin >> m >> f) || m < 0 || f < 0 || m > 15 || f > 15){
        cout << "Помилка введення!" << endl;
        return 0;
    }

    int bin[32];
    int count = 0;
    int t = m;
    while(t > 0){
        int tmp = t % 2;
        bin[count] = tmp;
        count ++;
        t /= 2;
    }

    int countM = 0;
    bool isGood = true;
    int countF = 0;
    int Index[4] = {0};
    int countI = 0;
    for(int i = 0; i <=3; i++){
        if((m & (1 << i)) && (f & (1 << i))){
            countM++;
        } 
        if((f & (1 << i) && (!(m & (1 << i))))){
             Index[countI] = 1;
            countI++;
        } 
        if((f & (1 << i))){
            countF++;
        }   

    }
    if(countF != countM){
        isGood = false;
    }


    

    for(int i = count - 1; i >=0; i--){
        cout << bin[i];
    }
    cout << endl;
    cout << countM << endl;
    cout << (isGood ? "YES" : "NO") << endl;
    if(isGood){
        cout << "0000" << endl;
    }else{
        for(int i = 0; i < 4; i++){
            cout << Index[i]; 
        }
    }


    

      
    cout << endl;

    cout << endl;

    return 0;
}