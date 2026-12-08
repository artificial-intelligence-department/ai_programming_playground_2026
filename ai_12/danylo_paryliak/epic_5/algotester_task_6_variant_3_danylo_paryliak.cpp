#include <iostream>
#include <string>

using namespace std;

int main(){

    int n;
    cin >> n;

    int tabl [10][10];
    for(int i = 0;i < n;i++ ){
        string row;
        cin >> row;

        for(int j = 0;j < n;j++){
            tabl[i][j] = row[j] - '0';
        }
    }

    int q;
    cin >> q;

    for(int i = 0;i < q;i++){
        int x,y;
        cin >> x >> y;

        int r = x - 1;
        int c = y - 1;

        if(tabl[r][c] != 0){
            cout << 1 << endl;
            cout << tabl[r][c] << endl;
            continue;
        }
        bool zan[10] = {false};

        for(int j = 0;j < n;j++){
            int digit = tabl[r][j];
            zan[digit] = true;
        }
        for(int j = 0;j < n;j++){
            int digit = tabl[j][c];
            zan[digit] = true;
        }
        int vilni[10];
        int count = 0;

        for(int digit = 1;digit <= n;digit++){
            if(zan[digit] == false){
                vilni[count] = digit;
                count++;
            }
        }
        cout << count << endl;
        if(count > 0){
            for(int j = 0;j < count;j++){
                cout << vilni[j];
                if(j + 1 < count){
                    cout << " ";
                }
            }
            cout << endl;
        }
    }

    return 0;
}