#include <iostream>
#include <cstring>
using namespace std;

int main(){
    char text[1001];
    fgets(text,1001,stdin);

    char*token=strtok(text,",\n");
    int counter=0;
    
    while(token!=nullptr){
        cout<<token;
        counter++;
        token=strtok(nullptr,",\n");
    }
    char** words=new char*[counter];
    char*token1=strtok(text,",\n");
    counter=0;
     while(token1!=nullptr){
        counter++;
        strcpy(words[counter],token1);
        token1=strtok(nullptr,",\n"); //мали би записати числа в масив далі виводити з зміною форматування перша літера завжди велика решта малі;
    }
    
    
    for (int i = 0; i < counter; i++)
    {
        delete [] words[i];
    }
    delete [] words;
    
}