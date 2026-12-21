#include <cstdio>


using namespace std;


int main (){
    int n, m;
    scanf("%d %d", &n, &m);

    if(n < 0 || m < 0 || n > 100 || n > 100){
        printf("Помилка введення! \n") ;
        return 0;
    }
   
    char **a = new char*[n];
    for(int i = 0; i < n; i++){
        a[i] = new char[m];
    }



    
    int *countV = new int[n];
    int *countTheBig = new int[n];


    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            scanf("%c", &a[i][j]); 
        }
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
            printf("%c", a[i][j]); 
        }
    }


    for(int i = 0; i < n; i++){
        int currC = 0;
        for(int j = 0; j < m; j++){
            if(a[i][j] = '.'){
                if(j !=0){
                    if(a[i][j - 1] == a[i][j]){
                        if(currC == 0) currC++;
                        currC++;
                    }
                    else{
                        if(currC > countTheBig[i]){
                            countTheBig[i] = currC;
                            currC = 0;
                        }
                        
                    }
                }
                countV[i]++;
            }
        }
    }


    for(int i = 0; i < n; i++){
        printf("%d %d", countV, countTheBig);
    }




    delete[] countTheBig;
    delete[] countV;


    for(int i = 0; i < n; i++){
        delete []a[i] ;
    }

    delete [] a;

    return 0;
}