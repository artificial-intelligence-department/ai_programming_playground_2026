//Ім'я судженого
#include <iostream>

using namespace std;

int main(){
    string text;
    string name;

    cin>>text;
    cin>>name;
    bool check=true;

    int i = 0;
    // [Критерій 9] Цикл while: проходить по кожній літері text, бо наперед невідомо, скільки літер введе користувач
    while (i < text.length())
    {
        if(name.find(text[i],0)!=string::npos){
            name[name.find(text[i],0)]='0';
            text[i]='0';
        }
        i++;
    }

    int j = 0;
    // [Критерій 8] Цикл do while: перевіряє, чи всі літери name позначені нулями; тіло виконається мінімум раз, бо name після введення не порожнє
    do
    {
        if(name[j]!='0'){
            check=false;
        }
        j++;
    } while (j < name.length());

    if(check){
        cout<<"YES";
    }else{
        cout<<"NO";
    }
}