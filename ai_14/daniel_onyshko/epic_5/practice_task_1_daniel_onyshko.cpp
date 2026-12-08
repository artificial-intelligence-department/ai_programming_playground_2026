//Class Practice Task
#include <cstdio>
#include <cstring>
#include <cctype>
#include <string>
#include <iostream>
 
void clearLine(){
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}
 
bool isLatinOrDigit(unsigned char c){
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || isdigit(c);
}
 
bool isValidText(const char *t){
    int len = strlen(t);
    if(len < 2 || t[len - 1] != '.'){
        return false;
    }
    bool hasWord = false;
    for(int i = 0; i < len - 1; i++){
        if(isLatinOrDigit(t[i])){
            hasWord = true;
        } else if(t[i] != ' '){
            return false;
        }
    }
    return hasWord;
}
 
bool isValidWord(const char *w){
    if(*w == '\0'){
        return false;
    }
    for(const char *p = w; *p != '\0'; p++){
        if(!isLatinOrDigit(*p)){
            return false;
        }
    }
    return true;
}
 
char **splitWords(const char *text, int &count){
    char buf[256];
    strcpy(buf, text);
    int len = strlen(buf);
    if(len > 0 && buf[len - 1] == '.'){
        buf[len - 1] = '\0';
    }
    char copy[256];
    strcpy(copy, buf);
    count = 0;
    char *tok = strtok(copy, " ");
    while(tok != nullptr){
        count++;
        tok = strtok(nullptr, " ");
    }
    if(count == 0){
        return nullptr;
    }
    char **words = new char *[count];
    int idx = 0;
    tok = strtok(buf, " ");
    while(tok != nullptr){
        words[idx] = new char[strlen(tok) + 1];
        strcpy(words[idx], tok);
        idx++;
        tok = strtok(nullptr, " ");
    }
    return words;
}
 
void freeWords(char **&words, int &count){
    for(int i = 0; i < count; i++){
        delete[] words[i];
    }
    delete[] words;
    words = nullptr;
    count = 0;
}
 
void countChars(const char *text, int &letters, int &digits, int &spaces){
    letters = 0;
    digits = 0;
    spaces = 0;
    for(const char *p = text; *p != '\0'; p++){
        unsigned char c = *p;
        if(isalpha(c)){
            letters++;
        } else if(isdigit(c)){
            digits++;
        } else if(c == ' '){
            spaces++;
        }
    }
}
 
void showStats(const char *text, int wordCount){
    int total = strlen(text);
    int letters, digits, spaces;
    countChars(text, letters, digits, spaces);
    double pl = total > 0 ? 100.0 * letters / total : 0.0;
    double pd = total > 0 ? 100.0 * digits / total : 0.0;
    double ps = total > 0 ? 100.0 * spaces / total : 0.0;
    printf("Текст:\t\"%s\"\n", text);
    printf("Символів: %d\n", total);
    printf("Слів: %d\n", wordCount);
    printf("Літер: %d (%5.1f%%)\n", letters, pl);
    printf("Цифр: %d (%5.1f%%)\n", digits, pd);
    printf("Пробілів: %d (%5.1f%%)\n", spaces, ps);
}
 
void selectionSort(char **arr, int n){
    for(int i = 0; i < n - 1; i++){
        int minIdx = i;
        for(int j = i + 1; j < n; j++){
            if(strcmp(arr[j], arr[minIdx]) < 0){
                minIdx = j;
            }
        }
        char *tmp = arr[i];
        arr[i] = arr[minIdx];
        arr[minIdx] = tmp;
    }
}
 
void showWordTable(char **words, int count){
    if(words == nullptr || count == 0){
        return;
    }
    printf("| N  | Слово           | Довж. |\n");
    int maxIdx = 0, minIdx = 0, total = 0;
    for(int i = 0; i < count; i++){
        int len = strlen(words[i]);
        total += len;
        if(len > (int)strlen(words[maxIdx])){
            maxIdx = i;
        }
        if(len < (int)strlen(words[minIdx])){
            minIdx = i;
        }
        printf("| %2d | %-15s | %5d |\n", i + 1, words[i], len);
    }
    printf("Найдовше слово: %s (%d)\n", words[maxIdx], (int)strlen(words[maxIdx]));
    printf("Найкоротше слово: %s (%d)\n", words[minIdx], (int)strlen(words[minIdx]));
    printf("Середня довжина: %.2f\n", (double)total / count);
 
    char **sorted = new char *[count];
    for(int i = 0; i < count; i++){
        sorted[i] = words[i];
    }
    selectionSort(sorted, count);
    printf("За абеткою:");
    for(int i = 0; i < count; i++){
        printf(" %s", sorted[i]);
    }
    printf("\n");
    char *best = sorted[0];
    int bestFreq = 1, cur = 1;
    for(int i = 1; i < count; i++){
        if(strcmp(sorted[i], sorted[i - 1]) == 0){
            cur++;
            if(cur > bestFreq){
                bestFreq = cur;
                best = sorted[i];
            }
        } else {
            cur = 1;
        }
    }
    printf("Найчастіше слово: %s (%d)\n", best, bestFreq);
    delete[] sorted;
}
 
void replaceWord(char *text, char **&words, int &count){
    char from[32], to[32];
    printf("Замінити слово: ");
    if(scanf("%31s", from) != 1){
        clearLine();
        return;
    }
    clearLine();
    printf("На слово: ");
    if(scanf("%31s", to) != 1){
        clearLine();
        return;
    }
    clearLine();
    if(!isValidWord(from) || !isValidWord(to)){
        printf("Помилка: слова мають складатися лише з латинських літер і цифр.\n");
        return;
    }
    std::string before(text);
    std::string body(text);
    body.erase(body.length() - 1);
    std::string f(from), t(to);
    int replaced = 0;
    size_t pos = 0;
    while((pos = body.find(f, pos)) != std::string::npos){
        bool leftOk = (pos == 0 || body[pos - 1] == ' ');
        size_t end = pos + f.length();
        bool rightOk = (end == body.length() || body[end] == ' ');
        if(leftOk && rightOk){
            body.replace(pos, f.length(), t);
            pos += t.length();
            replaced++;
        } else {
            pos++;
        }
    }
    std::string result = body + ".";
    if(result.length() > 255){
        printf("Помилка: результат перевищує 255 символів.\n");
        return;
    }
    strcpy(text, result.c_str());
    if(replaced > 0){
        freeWords(words, count);
        words = splitWords(text, count);
    }
    printf("Замін виконано: %d\n", replaced);
    printf("Було: \"%s\"\n", before.c_str());
    printf("Стало: \"%s\"\n", text);
    printf("Нова довжина: %d\n", (int)result.length());
}
 
bool equalIgnoreCase(const char *a, const char *b){
    while(*a != '\0' && *b != '\0'){
        if(tolower((unsigned char)*a) != tolower((unsigned char)*b)){
            return false;
        }
        a++;
        b++;
    }
    return *a == *b;
}
 
void compareWords(){
    char a[32], b[32];
    printf("Перше слово: ");
    if(scanf("%31s", a) != 1){
        clearLine();
        return;
    }
    clearLine();
    printf("Друге слово: ");
    if(scanf("%31s", b) != 1){
        clearLine();
        return;
    }
    clearLine();
    if(!isValidWord(a) || !isValidWord(b)){
        printf("Помилка: слова мають складатися лише з латинських літер і цифр.\n");
        return;
    }
    int r = strcmp(a, b);
    int sign = r < 0 ? -1 : (r > 0 ? 1 : 0);
    const char *expl = sign < 0 ? "перше слово менше" : (sign > 0 ? "перше слово більше" : "слова рівні");
    printf("strcmp: %d -> %s\n", sign, expl);
    std::string sa(a), sb(b);
    printf("Рівні (==): %s\n", sa == sb ? "так" : "ні");
    printf("Рівні без урахування регістру: %s\n", equalIgnoreCase(a, b) ? "так" : "ні");
    printf("Довжини: %d і %d\n", (int)sa.length(), (int)sb.length());
    std::string cat = sa + " & " + sb;
    printf("Конкатенація: \"%s\" (%d)\n", cat.c_str(), (int)cat.length());
}
 
void charInfo(const char *text){
    char ch;
    printf("Введіть символ: ");
    if(scanf("%c", &ch) != 1 || ch == '\n'){
        printf("Помилка: символ не введено.\n");
        return;
    }
    clearLine();
    unsigned char uc = ch;
    printf("Символ: '%c'\n", ch);
    printf("Код: %d (hex 0x%x, oct 0%o, bin ", uc, uc, uc);
    for(int b = 7; b >= 0; b--){
        putchar('0' + ((uc >> b) & 1));
    }
    printf(")\n");
    const char *type;
    if(isupper(uc)){
        type = "велика літера";
    } else if(islower(uc)){
        type = "мала літера";
    } else if(isdigit(uc)){
        type = "цифра";
    } else if(isspace(uc)){
        type = "пробільний символ";
    } else {
        type = "інший символ";
    }
    printf("Тип: %s\n", type);
    if(isalpha(uc)){
        int other = isupper(uc) ? tolower(uc) : toupper(uc);
        printf("Інший регістр: '%c'\n", other);
    }
    unsigned char next = uc + 1;
    if(isprint(next)){
        printf("Наступний символ: '%c'\n", next);
    } else {
        printf("Наступний символ: недрукований (код %d)\n", next);
    }
    int occ = 0, first = 0;
    const char *p = strchr(text, ch);
    while(p != nullptr){
        if(occ == 0){
            first = (int)(p - text) + 1;
        }
        occ++;
        p = strchr(p + 1, ch);
    }
    if(occ == 0){
        printf("У тексті цей символ не зустрічається.\n");
    } else {
        printf("Входжень у тексті: %d, перше на позиції %d\n", occ, first);
    }
}
 
void newSentence(char *text, char **&words, int &count){
    printf("Введіть речення (крапка після останнього слова):\n");
    std::string sentence, w;
    int read = 0;
    bool finished = false;
    while(std::cin >> w){
        if(read > 0){
            sentence += " ";
        }
        sentence += w;
        read++;
        if(w[w.length() - 1] == '.'){
            finished = true;
            break;
        }
    }
    if(!finished){
        std::cin.clear();
        printf("Помилка: речення не завершено крапкою.\n");
        return;
    }
    clearLine();
    if(sentence.length() > 255 || !isValidText(sentence.c_str())){
        printf("Помилка: речення має складатися з латинських літер, цифр\n");
        printf("і пробілів, завершуватися крапкою та містити не більше 255 символів.\n");
        return;
    }
    strcpy(text, sentence.c_str());
    freeWords(words, count);
    words = splitWords(text, count);
    printf("Прочитано слів: %d\n", read);
    printf("Новий текст: \"%s\"\n", text);
    printf("Довжина: %d\n", (int)sentence.length());
}
 
int main(){
    char text[256];
    printf("Введіть текст (до 255 символів, крапка в кінці): ");
    if(fgets(text, sizeof(text), stdin) == nullptr){
        printf("Помилка вводу\n");
        return 1;
    }
    if(strchr(text, '\n') == nullptr && strlen(text) == 255){
        int c = getchar();
        if(c != '\n' && c != EOF){
            printf("Помилка: текст довший за 255 символів.\n");
            return 1;
        }
    }
    text[strcspn(text, "\r\n")] = '\0';
    if(!isValidText(text)){
        printf("Помилка: текст має складатися з латинських літер, цифр\n");
        printf("і пробілів та завершуватися крапкою.\n");
        return 1;
    }
    int wordCount = 0;
    char **words = splitWords(text, wordCount);
    int option = -1;
    do {
        printf("\n=========Меню=========\n");
        printf("1 Показати текст і статистику\n");
        printf("2 Таблиця слів\n");
        printf("3 Замінити слово\n");
        printf("4 Порівняти два слова\n");
        printf("5 Інформація про символ\n");
        printf("6 Ввести нове речення\n");
        printf("0 Вийти\n");
        printf("Ваш вибір: ");
        int r = scanf("%d", &option);
        if(r == EOF){
            break;
        }
        if(r == 0){
            printf("Помилка: введіть номер пункту меню.\n");
            clearLine();
            option = -1;
            continue;
        }
        int next = getchar();
        if(next != '\n' && next != EOF){
            printf("Помилка: введіть номер пункту меню.\n");
            if(next != '\n'){
                clearLine();
            }
            option = -1;
            continue;
        }
        switch(option){
            case 1: showStats(text, wordCount); break;
            case 2: showWordTable(words, wordCount); break;
            case 3: replaceWord(text, words, wordCount); break;
            case 4: compareWords(); break;
            case 5: charInfo(text); break;
            case 6: newSentence(text, words, wordCount); break;
            case 0: break;
            default: printf("Помилка: пункту %d немає в меню.\n", option);
        }
    } while(option != 0);
    freeWords(words, wordCount);
    return 0;
}

