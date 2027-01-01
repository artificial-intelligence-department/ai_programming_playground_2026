#include <cstdio>
#include <cstring>

using namespace std;

void CompressLine(const char* orig, char* compressed, int len) {
    char* temp = new char[len*5];
    int origInd = 0;
    int tempInd = 0;

    while(orig[origInd] != '\0') {
        char ch = orig[origInd];
        int currCnt = 0;
        while (orig[origInd] == ch) {
            currCnt++;
            origInd++;
        }
        temp[tempInd++] = ch;
        
        char digits[16];
        int digitsCnt = 0;
        int n = currCnt;
        while(n > 0) {
            digits[digitsCnt++] = (n%10) + '0';
            n /= 10;
        }

        for (int i = digitsCnt-1; i >= 0; i--) {
            temp[tempInd++] = digits[i];
        }
    } 

    strcpy(compressed, temp);
    delete[] temp;
}

int main() {
    char* str = new char[1001];
    if (scanf("%1000s", str) != 1) {
        printf("Invalid input\n");
        delete[] str;
        return 0;
    }
    int len = strlen(str);

    char* compressed = new char[1001];

    CompressLine(str, compressed, len);
    printf("%s", compressed);

    char bestChar;
    int bestCnt = 0;
    int currInd = 0;

    while(currInd < len) {
        char ch = str[currInd];
        int cnt = 0;
        while(str[currInd] == ch) {
            cnt++;
            currInd++;
        }
        if (cnt > bestCnt) {
            bestChar = ch;
            bestCnt = cnt;
        }
    }

    printf("\n%c %d", bestChar, bestCnt);

    int compLen = strlen(compressed);
    if (compLen < len) printf("\nYES\n");
    else printf("\nNO\n");

    delete[] str;
    return 0;
}