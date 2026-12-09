#include <iostream>
using namespace std;
int main(){

    string alphabet = "azxcvbnmasdfghjklqwertyuiopZXCVBNMASDFGHJKLQWERTYUIOP";
    int count_name[52] = {};
    int count_word[52]= {};
    string words, name;
    
    cin>>words>>name;
    int word_len = words.length();
    int name_len = name.length();
    for (int i = 0; i<52; i++){
        for(int j =0; j<word_len; j++){
            if (alphabet[i]==words[j]) count_word[i]++;
        }
    }
    for (int i = 0; i<52; i++){
        for(int j =0; j<name_len; j++){
            if (alphabet[i]==name[j]) count_name[i]++;
        }
    }
    bool possible = true;
    for(int i =0; i< 52; i++){
        if(count_word[i]<count_name[i]){
            possible=false;
            break;
        }
    }
    if(possible){
        cout<<"YES";
    }else{
        cout<<"NO";
    }
    return 0;
}