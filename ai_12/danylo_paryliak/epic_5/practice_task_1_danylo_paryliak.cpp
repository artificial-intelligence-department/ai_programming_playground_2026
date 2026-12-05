#include <iostream>
#include <string>
#include <cctype>
#include <cstring>
#include <cstdio>

using namespace std;

bool isValidText (const char* text){
    int len = strlen(text);
    if(len == 0 || text[len - 1]!='.'){
        return false;
    }
    bool hasWord = false;
    for(int i = 0;i < len -1;i++){
        unsigned char ch = (unsigned char)text[i];
        if(isalpha(ch)||isdigit(ch)){
            hasWord = true;
        }else if(ch!=' '){
            return false;
        }
    }
    return hasWord;
}

char** splitWords(const char* text,int &count){
    int limit = strlen(text)- 1;
    count = 0;
    for(int i = 0;i < limit;i++){
        if(text[i] != ' '&&( i == 0 || text[i - 1] == ' ' )){
            count++;
        }
    }
    if(count == 0){
        return nullptr;
    }

    char** words = new char* [count];
    int wordIndex = 0;

    for (int i = 0; i < limit; i++){
        if(text[i] != ' '&&( i == 0 || text[i - 1] == ' ' )){
            int start = i;
            int end = start;
            while(end < limit && text[end] != ' '){
                end++;
            }
            int wordLen = end - start;
            char temp[256];

            for(int j = 0; j < wordLen;j++){
                temp[j] = text[start + j];
            }
            temp[wordLen] = '\0';

            char* word = new char[wordLen + 1];
            strcpy(word, temp);

            words[wordIndex] = word;
            wordIndex++;
        }

    }
    return words;
}

void freeWords(char **&words, int &count){
    if(words != nullptr){
        for(int i = 0; i < count;i++){
        delete[] words[i];
        }
        delete[] words;
        words = nullptr;
        count = 0;
    }
}

void countChars(const char* text,int &letters,int &digits, int &spaces){
    letters = 0;
    digits = 0;
    spaces = 0;

    const char* p = text;
    while(*p != '\0'){
    unsigned char ch = static_cast<unsigned char> (*p);
        if(isalpha(ch)){
            letters++;
        }
        else if(isdigit(ch)){
            digits++;
        }
        else if(isspace(ch)){
            spaces++;
        }
        p++;
    }
}

void showStats(const char* text,int count){
    int letters, digits, spaces;
    countChars(text, letters, digits, spaces);
    int total = strlen(text);
        double lettersPct = 0.0;
        double digitsPct = 0.0;
        double spacesPct =0.0;
        //підрахунок в процентах(літери,цифри,пробіли)
        if(total > 0){
        lettersPct = letters * 100.0 / total; 
        digitsPct = digits * 100.0 / total;
        spacesPct = spaces * 100.0 / total;
        }

        printf("Текст:\t\"%s\"\n",text);
        printf("Символів: %5d\n",total); 
        printf("Слів: %5d\n",count);
        printf("Літер: %5d (%5.1f%%)\n",letters, lettersPct);
        printf("Цифр: %5d (%5.1f%%)\n", digits, digitsPct);
        printf("Пробілів: %5d (%5.1f%%)\n",spaces, spacesPct);
}

void showWordTable(char* const* words,int count){ 
    if(words == nullptr || count <= 0){
        printf("Слів немає!\n");
        return;
    }

    printf("+----+-----------------+--------+\n");
    printf("| %2s | %-20s | %10s |\n", "N", "Слово", "Довж.");
    printf("+----+-----------------+--------+\n");

    int longestIndex = 0;
    int shortestIndex = 0;
    int sumLen = 0;

    for(int i = 0;i < count;i++){
        int len = static_cast<int>(strlen(words[i]));
        sumLen += len;

        if(len > static_cast<int>(strlen(words[longestIndex]))){
            longestIndex = i;
        }
        if(len < static_cast<int>(strlen(words[shortestIndex]))){
            shortestIndex = i;
        }
        printf("| %2d | %-15s | %6d |\n", i + 1, words[i], len);
    }   

    printf("+----+-----------------+--------+\n");

    double avgLen = static_cast<double>(sumLen)/count;
    printf("Найдовше слово: %s (%d)\n",words[longestIndex], static_cast<int>(strlen(words[longestIndex])));
    printf("Найкоротше слово: %s (%d)\n",words[shortestIndex], static_cast<int>(strlen(words[shortestIndex])));
    printf("Середня довжина: %.2f\n",avgLen);

    const char** sorted = new const char*[count];
    for(int i = 0;i < count;i++){
        sorted[i] = words[i];
    } 

    for(int i = 0;i < count - 1;i++){
        for(int j = i + 1; j < count;j++){
            if(strcmp(sorted[i],sorted[j]) > 0){
                const char* tmp = sorted[i];
                sorted[i] = sorted[j];
                sorted[j] = tmp;
            }
        }
    }

    printf("За абеткою:");
    for(int i = 0; i < count;i++){
        printf(" %s",sorted[i]);
    }
    printf("\n");

    const char* bestWord = sorted[0];
    int bestFreq = 0;

    for(int i = 0; i < count;i++){
        int freq = 1;
        while(i + 1 < count && strcmp(sorted[i],sorted[i + 1])== 0){
            freq++;
            i++;
        }
        if(freq > bestFreq || (freq == bestFreq && strcmp(sorted[i],bestWord)< 0)){
            bestFreq = freq;
            bestWord = sorted[i];
        }
    }
    printf("Найчастіше слово: %s (%d)\n",bestWord,bestFreq);

    delete[] sorted;
}

bool isVailidNewWord(const string& word){
    if(word.empty()){
        return false;
    }

    for(size_t i = 0;i < word.length();i++){
        unsigned char ch = static_cast<unsigned char>(word[i]);
        if(!isalpha(ch) && !isdigit(ch)){
            return false;
        }
    }
    return true;
}

void replaceWord(char* text, char**& words, int& count){
    string fromWord;
    string toWord;

    printf("Змінити слово: ");
        if(!(cin >> fromWord)){
            printf("Помилка вводу!\n");
            cin.clear();
            cin.ignore(10000,'\n');
            return;
        }

    printf("Нове слово: ");
        if(!(cin >> toWord)){
            printf("Помилка вводу нового слова!\n");
            cin.clear();
            cin.ignore(10000,'\n');
            return;
        }

    cin.ignore(10000,'\n');

    if(!isVailidNewWord(toWord)){
        printf("Помилка: нове слово має бути з латинських літер та чисел!\n");
        return;
    }

    string oldText(text);
    string newText = oldText;
    size_t pos = 0;
    int replacements = 0;

    while(!fromWord.empty()){ //до поки слово для пошуку не пусте
        size_t found = newText.find(fromWord, pos); // шукаємо fromWord у newTex з позиуії pos
        if(found == string::npos){ //якщо нічого не знайдено то виходим з циклу
            break;
        }

    size_t afterPos = found + fromWord.length();
    bool leftOk = (found == 0) || (newText[found - 1]== ' ');
    bool rightOk = (afterPos == newText.length()) || (newText[afterPos] == ' ') || (newText[afterPos] == '.');
        if(leftOk && rightOk){
            newText.replace(found, fromWord.length(), toWord);
            replacements++;
            pos = found + toWord.length();
        }
        else{
            pos = found + 1;
        }
    }

    if(newText.length() > 255){
        printf("Помилка: після заміни розмір тексту перевищив 255 символів!\n");
        return;
    }

    strcpy(text, newText.c_str()); // Записуємо оновлений рядок у буфер text
    freeWords(words, count); // Звільняємо старий динамічний масив слів
    words = splitWords(text, count); // Будуємо новий масив слів за оновленим текстом

    printf("Замін було виконано: %d\n", replacements);
    printf("Було: \"%s\"\n",oldText.c_str());
    printf("Стало: \"%s\"\n", text);
    printf("Нова довжина: %d\n",static_cast<int>(strlen(text)));

}

int countWordInText(const char* text, const string& target){
    if(text == nullptr || target.empty()){
        return 0;
    }

    string str(text); // Створюємо копію C-рядка text у вигляді std::string для зручного пошуку слів (.find)
    size_t pos = 0;
    int cnt = 0;

    while(true){
        size_t found = str.find(target,pos);
        if(found == string::npos){
            break;
        }
        size_t afterPos = found + target.length();
        bool leftOk = (found == 0) || (str[found - 1] == ' ');
        bool rightOk = (afterPos == str.length()) || (str[afterPos] == ' ') || (str[afterPos] == '.');
        if(leftOk && rightOk){
            cnt++;
            pos = found + target.length();
        }
        else{
            pos = found + 1;
        }
    }
    return cnt;
}

string toLowerStr(const string& s){
    string res = s;
    for (size_t i = 0; i < res.length();i++){
        res[i] = static_cast<char>(tolower(static_cast<unsigned char>(res[i])));
    }
    return res;
}

void compareWords(const char* text){
    string word1;
    string word2;

    printf("Перше слово: ");
    if(!(cin >> word1)){
        printf("Помилка вводу!\n");
        cin.clear();
        cin.ignore(10000,'\n');
        return;
    }

    printf("Друге слово: ");
    if(!(cin >> word2)){
        printf("Помилка вводу!\n");
        cin.clear();
        cin.ignore(10000,'\n');
        return;
    }
    cin.ignore(10000,'\n');

    bool exactEqual = (word1 == word2);
    bool equalNoCase = (toLowerStr(word1) == toLowerStr(word2));

    printf("\n--- Результат порівняння ---\n");
    printf("Слово 1: \"%s\" (довжина: %zu)\n", word1.c_str(), word1.length());
    printf("Слово 2: \"%s\" (довжина: %zu)\n", word2.c_str(), word2.length());

    if(exactEqual){
        printf("Рівність (з урахуванням регістру): однакові\n");
    } 
    else if (equalNoCase) {
        printf("Рівність (з урахуванням регістру): різні (однакові без урахування регістру)\n");
    }
     else {
        printf("Рівність: різні\n");
    }
    int cmp = strcmp(word1.c_str(), word2.c_str());
    if (cmp < 0) {
        printf("За абеткою раніше йде: \"%s\"\n", word1.c_str());
    }
    else if (cmp > 0) {
        printf("За абеткою раніше йде: \"%s\"\n", word2.c_str());
    } 
    else {
        printf("За абеткою: позиція однакова\n");
    }

    if (word1.length() > word2.length()) {
        printf("Довше слово: \"%s\" (на %zu симв.)\n", word1.c_str(), word1.length() - word2.length());
    } 
    else if (word2.length() > word1.length()) {
        printf("Довше слово: \"%s\" (на %zu симв.)\n", word2.c_str(), word2.length() - word1.length());
    } 
    else {
        printf("Довжина однакова (%zu симв.)\n", word1.length());
    }

    printf("Зустрічається в тексті \"%s\": %d раз(и)\n", word1.c_str(), countWordInText(text, word1));
    printf("Зустрічається в тексті \"%s\": %d раз(и)\n", word2.c_str(), countWordInText(text, word2));
}

void printBinary8(unsigned char u){
    for(int bit = 7;bit >= 0;bit--){
        printf("%d",(u >> bit)& 1);
    }
}

void enterNewSentence(char* text,char**& words, int& count){
    printf("Введіть нове речення (крапка після останнього слова):\n");

    string token;
    string builtSentence;
    int readWords = 0;
    bool finishedWithDot = false;

    while(cin >> token){
        readWords++;
        bool endsWithDot = false;
        string cleanWord;

        for(size_t i = 0; i < token.size(); i++){
            if(token[i] == '.'){
                endsWithDot = true;
                break;
            }
            cleanWord += token[i];
        }
        if(!cleanWord.empty()){
            if (!builtSentence.empty()) {
                builtSentence += ' ';
            }
            builtSentence += cleanWord;
        }
        if (endsWithDot) {
            builtSentence += '.';
            finishedWithDot = true;
            break;
        }
    }
        cin.ignore(10000, '\n');
        
        if (!finishedWithDot) {
        printf("Помилка: речення має закінчуватися крапкою!\n");
        return;
        }

        if (builtSentence.size() > 255) {
        printf("Помилка: довжина нового речення перевищує 255 символів!\n");
        return;
        }

        if (!isValidText(builtSentence.c_str())) {
        printf("Помилка: некоректне речення (дозволені лише латинські літери, цифри, пробіли та крапка в кінці)!\n");
        return;
        }

        strcpy(text, builtSentence.c_str());
        freeWords(words, count);
        words = splitWords(text, count);

        printf("Прочитано слів: %d\n", readWords);
        printf("Новий текст: \"%s\"\n", text);
        printf("Довжина: %zu\n", builtSentence.size());
}

void charInfo(const char* text){
    char ch;
    printf("Введіть символ: ");
    if(scanf(" %c", &ch)!= 1){
        printf("Помилка ввводу!\n");
    int c;
    while ((c = getchar()) != '\n' && c != EOF){}
    return;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}

    unsigned char u = static_cast<unsigned char>(ch);

    printf("\n--- Інфа про символ ---\n");
    printf("Символ: '%c'\n",ch);
    printf("Код: '%u' (hex 0x%02.x, oct 0%03o, bin ",u,u,u);
    printBinary8(u);
    printf(")\n");

    if(isupper(u)){
        printf("Тип: велика літера\n");
        printf("Інший регістр: '%c'\n", static_cast<char>(tolower(u)));
    }
    else if(islower(u)){
        printf("Тип: мала літера\n");
        printf("Інший регістр: '%c'\n", static_cast<char>(toupper(u)));
    }
    else if(isdigit(u)){
        printf("Тип: цифра\n");
    }
    else if(isspace(u)){
        printf("Тип: пробіл\n");
    }
    else{
        printf("Тип: інший символ\n");
    }

    if(u < 255){
        unsigned char nextU = static_cast<unsigned char>(u + 1);
        printf("Наступний символ за кодом: '%c' (код %u)\n",static_cast<char>(nextU),nextU);
    }
    else{
        printf("Наступний символ за кодом: відсутній (максимальний код 255)\n");
    }

    int countInText = 0;
    int firstPos = -1;
    int len = static_cast<int>(strlen(text));

    for(int i = 0; i < len;i++){
        if(text[i] == ch){
            countInText++;
            if(firstPos == -1){
                firstPos = i + 1;
            }
        }
    }

    if(countInText > 0){
        printf("Входжень у текст: %d, перше на позиції %d\n",countInText,firstPos);
    }
    else{
        printf("У тексті не зустрічається(\n");
    }
}

int main(){
    char text[256];
    printf("Введіть текст (до 255 символів, крапка в кінці):");

    fgets(text,256,stdin);
    int len = strlen(text);
    if(len > 0 && text[len - 1] == '\n'){
        text[len - 1] = '\0';
    }

    if(isValidText(text) == false){
        printf("Помилка! Некоректний ввід!\n");
        return 0;
    }
    
    int count = 0;
    char** words = splitWords(text,count);
    
    int choice = -1;
    do{
        printf("\n---- МЕНЮ ----\n");
        printf("1. Показати статистику\n");
        printf("2. Показати слова\n");
        printf("3. Змінити слово\n");
        printf("4. Порівняти два слова\n");
        printf("5. Інформація про символ\n");
        printf("6. Ввести нове речення\n");
        printf("0. Вихід\n");
        printf("Ваш вибір: ");

        if(scanf("%d", &choice)!= 1){
            printf("Помилка введення!\n");
            int ch;
            while((ch = getchar()) != '\n' && ch != EOF){}
            choice = -1;
            continue;
        }
        switch (choice) {

            case 1:
                showStats(text,count);
                break;

            case 2:
                showWordTable(words, count);
                break;

            case 3:
                replaceWord(text, words, count);
                break;

            case 4:
                compareWords(text);
                break;
            
            case 5:
                charInfo(text);
                break;

            case 6:
                enterNewSentence(text,words,count);
                break;
            
            case 0:
                printf("Вихід з програми\n");
                break;
            
            default:
                printf("Невірний пункт меню! Спробуйте ще раз.\n");
                break;
        }
    }while(choice != 0);
    


    freeWords(words, count);

   
    return 0;
}