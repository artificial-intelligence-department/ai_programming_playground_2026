/*
Algotester self practice task Найдорожчий подарунок
Перерва Олександр
ШІ-11
*/
#include <iostream>
#include <string>

using namespace std;

int main() {
    int n;
    string text;
    if (!(cin>>n>>text)){
        return 1;
    }
    long long best = n;
    for (int c = 1; c <= n; ++c){
        long long max_k = n / c;
        if(max_k < 2){
            break;
        }
        if(max_k * max_k * c <= best){
            continue;
        }
        if(c <= 6) {
            long long total = 1;
            for (int i = 0; i < c; ++i){
                total *= 3;
            }
            for(long long t = 0; t < total; ++t){
                char r[7];
                long long tmp = t;
                for (int i = c - 1; i >= 0; --i){
                    r[i] = char('a' + (tmp % 3));
                    tmp /= 3;
                }
                r[c] = '\0';
                long long k = 0;
                int pos = 0;
                while(k < max_k) {
                    int index = 0;
                    while (index < c && pos < n){
                        if (text[pos] == r[index]){
                            ++index;
                        }
                        ++pos;
                    }
                    if(index == c){
                        ++k;
                    } else{
                        break;
                    }
                }
                if(k >= 2){
                    long long price = k * k * c;
                    if(price > best){
                        best = price;
                    }
                }
            }
        }
    }
    cout<<best<<endl;
}