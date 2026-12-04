#include <iostream>
#include <string>
#include <algorithm>

int main() {
    int n; std::cin >> n;
    std::string s; std::cin >> s;

    int maxLen = 1;
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < 2; k++) {
            int l = i; int r = i + k;
            // Критерій 11: continue пропускає парний центр за межами рядка, break зупиняє розширення паліндрома
            if (r >= n) continue;
            // Критерій 9: цикл while - розширює паліндром від центру, поки символи збігаються
            while (true) {
                if (l < 0 || r >= n || s[l] != s[r]) break;
                maxLen = std::max(maxLen, r - l + 1);
                l--; r++;
            }
        }
    }

    std::cout << maxLen;

    return 0;
}