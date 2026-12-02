#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    unsigned long long a;
    cin >> a;

    int matrix[8][8];

    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            matrix[i][j] = (a >> i * 8 + j) & 1;
        }
    }
    int N;
    cin >> N;
    int state;
    int y, x;
    for (int i = 0; i < N; i++)
    {
       
        scanf("%d %d", &y, &x);
        matrix[y-1][x-1]=!matrix[y-1][x-1];//не важливо де змінювати бо кілкьість змін парна
        for (int i = 0; i < 8; i++)
        {
            if(matrix[y-1][i]==1){
                matrix[y-1][i]=0;
            }else{
                matrix[y-1][i]=1;
            }
        }
        for (int i = 0; i < 8; i++)
        {
            if(matrix[i][x-1]==1){
                matrix[i][x-1]=0;
            }else{
                matrix[i][x-1]=1;
            }
        }

    }
    unsigned long long sum=0;
    unsigned long long momental_num=0;//без цього не працює
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            if(matrix[i][j]!=0){
                momental_num=matrix[i][j]*pow(2,(i*8+j));
            }
            
            sum+=momental_num;
            momental_num=0;
        }
    }
    cout<<sum;

}