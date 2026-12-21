#include <iostream>

using namespace std;
int main()
{
    int m,f,test;
    cin>>m;
    if(cin.fail()||m<0||m>15){cout<<"Wrong input"<<endl;return 0;}
    cin>>f;
    if(cin.fail()||f<0||f>15){cout<<"Wrong input"<<endl;return 0;}
    printf("%b\n",m);
    /*Як я зрозумів потрібно було дивитись по зсуву на кожен біт, але забув використання побітових операцій.
    Але побачив рядок "Якщо f = 0, підходить будь-який товар" можливо це та заковирка яку треба було знайти
    :)
    */
}