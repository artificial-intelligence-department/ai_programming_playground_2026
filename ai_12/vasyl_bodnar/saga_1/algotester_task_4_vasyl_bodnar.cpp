#include <iostream>

using namespace std;

int main(){
    int n;
    if(!(cin >> n) || n < 0){
        return 0;
    }

    char* s = new char[n + 1]; // виконаний критерій 17: вказівники, динамічні масиви через new (звільняються через delete[])
    int* nums = new int[n];
    int* rank = new int[n + 2]{};

    bool possible = true;
    for(int i = 0; i < n; i++){
        if(!(cin >> nums[i]) || nums[i] < 1 || nums[i] > n || rank[nums[i]] != 0){
            possible = false;
            break;
        }

        rank[nums[i]] = i + 1;
    }

    const char alphabet[] = "abcdefghijklmnopqrstuvwxyz";
    int letter = 0;

    if(possible){
        for(int i = 0; i < n; i++){
            if(i > 0 && rank[nums[i - 1] + 1] > rank[nums[i] + 1]){
                letter++;
            }

            if(letter == 26){
                possible = false;
                break;
            }
            s[nums[i] - 1] = alphabet[letter];
        }
    }

    s[n] = '\0';
    if(possible){
        cout << s << '\n';
    }
    else {
        cout << -1 << '\n';
    }

    delete[] rank;
    delete[] nums;
    delete[] s;
    return 0;
}