/*
    lab 3 v1
    Соколовський Дмитро
    ШІ-12
*/
#include <iostream>
#include <string>

using namespace std;

int main()
{
    int N , k = 0;
    cin >> N;
    cin.ignore(10000, '\n');
    for(int i = 0; i < N; i++)
    {
        string line;
        getline(cin , line);
        for(int j = 0; j < line.length(); j++)
        {
            if(line[j] == '#' && (j == 0 || line[j - 1] != '#'))
            {
                k++;
            }
        }
    }
    cout << k;
    return 0;
}