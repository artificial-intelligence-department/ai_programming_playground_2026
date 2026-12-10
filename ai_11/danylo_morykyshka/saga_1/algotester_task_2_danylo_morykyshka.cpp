#include  <iostream>
#include <string>
using namespace std;

int main()
{
    int N;
    int M;
    cin >> N >> M;
    string rev;
    cin >> rev;
    
    string bot;
    cin >> bot;
    
    int generalcount = 0;
    for (int i = 0; i < M; i++)
    {
        int countOfFalses = 0;
        int revCount = 0;
        for (int j = i; j < N + i; j++)
        {
            if(rev[revCount] != bot[j]){
                countOfFalses++;
            }
            revCount++;
           
        }
        /*
         * В зовнішньому циклі я застосовую ключові слова break та continue:
         * для перевірки меж циклу - break
         * пропуск ітерації щоб не було збільшення кількості підрядків - continue
         *
        */ 
        
        if(M - i < N){
            break;
        }
        if(countOfFalses > 1){
            continue;
        }
        generalcount++;
        
    }
    cout << generalcount;
}