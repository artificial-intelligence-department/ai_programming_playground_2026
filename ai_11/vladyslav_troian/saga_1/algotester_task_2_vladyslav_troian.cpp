// Допоможе чи заб'є?
#include <iostream>
#include <string>
using namespace std;

int main()
{
    int k;
    cin >> k;
    string message;
    cin >> message;
    string temp = "000000";
    int index = -10;
    for (int i = 0; i < message.length(); i++){;
        if (message[i] == 'T' && i != index){
            int j = i;
            for (; j < i + 6; j++){
                if (j >= message.length()){
                    break;
                }
                temp[j-i] = message[j];
            }
            if (temp == "TOILET"){
                k--;
                index = j-1;
            }
        }
    }
    if (k <= 0){
        cout << "YES" << endl;
        return 0;
    }
    cout << "NO" << endl;
    return 0;
}