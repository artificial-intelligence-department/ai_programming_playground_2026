#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;
void normalise(char*&input){
    for (int i = 0; i < strlen(input); i++)
    {
        if(i==0){
            input[i]=toupper(input[i]);
        }else{
            input[i]=tolower(input[i]);
        }
    }
    
}
void nameCut(char*&input){
    input[0]=toupper(input[0]);
    input[1]='.';
    input[2]='\0';
}
bool lCompare(char*input1,char*input2){
    for (int i = 0; i < strlen(input1); i++)
    {
        input1[i]=tolower(input1[i]);
    }
    for (int i = 0; i < strlen(input2); i++)
    {
        input2[i]=tolower(input2[i]);
    }
    return (strcmp(input1,input2)==0);
    
}
int main(){
    int n;
    scanf("%d",&n);
    char input[43];
    char **input_arr= new char*[n*2];
    for (int i = 0; i < n*2; i++)
    {
        input_arr[i]=new char[43];
        scanf("%s",input);
        strcpy(input_arr[i],input);
    }


    for (int i = 0; i < n; i++)
    {
        nameCut(input_arr[i*2]);
        normalise(input_arr[i*2+1]);
        printf("%s %s\n", input_arr[i*2+1],input_arr[i*2]);
    }
    int counter=n;
    for (int i = 0; i < n; i++)
    {

        for (int j = i+1; j < n; j++)
        {
            counter-=lCompare(input_arr[i*2+1],input_arr[j*2+1]);
        }
        
    }
    printf("%d",counter);
    for (int i = 0; i < n*2; i++)
    {
        delete[] input_arr[i];
    }
    delete[] input_arr;
    return 0;
}