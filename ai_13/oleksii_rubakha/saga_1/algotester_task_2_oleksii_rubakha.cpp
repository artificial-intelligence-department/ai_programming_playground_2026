#include <iostream>
#include <string>

// Критерій 12: рекурсивна функція - перевіряє, чи є s[l..r] паліндромом: порівнює крайні символи і викликає себе для внутрішньої частини
bool isPal(const std::string& s, int l, int r) {
    if (l >= r) return true;
    if (s[l] != s[r]) return false;
    return isPal(s, l + 1, r - 1);
}

int main(){

    std::string s; std::cin>>s;
    while(isPal(s, 0, int(s.length()) - 1)) {
        s.erase(0,1);
        if (s.empty()){
            std::cout<<-1;
            return 0;
        }
    }
    std::cout<<s.length();
    return 0;
}