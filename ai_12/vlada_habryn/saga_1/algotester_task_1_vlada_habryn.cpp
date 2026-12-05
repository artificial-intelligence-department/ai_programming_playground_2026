#include <iostream>
using namespace std;

int main(){
    int n;
    cin>>n;
    // Критерій 6: одновимірний масив для збереження введених чисел
    int a[100];
    int sum = 0;
    int left = 0;
    for(int i = 0;i<n; i++){
        cin>>a[i];
        sum +=a[i];
    }
    bool found = false;
    for(int i = 0;i<n-1; i++){
        left +=a[i];
        // Критерій 11: continue для переходу до наступної ітерації, break для завершення пошуку
        if(left != sum-left){
            continue;
        }
        else {
            found = true;
            break;
        }
    }
    if(found == true){
        cout<<"TAK"<<endl;
    }
    else{
        cout<<"NI"<<endl;
    }

    return 0;
}

