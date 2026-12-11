/*  Practise task
    group: ShI-12,team 3
    Pylypiak Oleh*/
#include <cstdio>
#include <cstring>
#include <cctype>
#include <string>
#include <iostream>

bool pravylniyvvid(const char *text){
    bool hasWord=false;
    size_t dovzhyna=strlen(text);
    if(dovzhyna < 2){
        return false;
    }
    if(text[dovzhyna-1]!= '.'){
        return false;
    }
    for(size_t i=0; i<dovzhyna-1; i++){
        if((text[i] >= 'a' && text[i] <= 'z') || (text[i] >= 'A' && text[i] <= 'Z')){
            hasWord = true;
        } 
        else if(text[i] >= '0' && text[i] <= '9'){
            hasWord = true;
        }
        else if(text[i] == ' '){} 
        else{
            return false;
        }
    }
    if(!hasWord){
       return false;
    }
    return true;
}

char **splitWords(const char *text, int &count){
    char tekst[256];
    strcpy(tekst, text);
    char **words=new char *[128];
    count=0;
    char *temp = strtok(tekst, " .");
    while (temp != NULL){
        words[count] = new char[strlen(temp) + 1];
        strcpy(words[count], temp);
        count++;
        temp = strtok(NULL, " .");
    }
    return words;
}

void freeWords(char **&words, int &count){
    if(words == nullptr){
        return;
    }
    for(int i=0; i<count; i++){
        delete[] words[i];
        words[i]=nullptr;
    }
    delete[] words;
    words=nullptr;
    count=0;
}

void countChars(const char *text, int &letters, int &digits, int &spaces){
    letters=0;
    digits=0;
    spaces=0;
    for (const char *p = text; *p != '\0'; p++) {
        if ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z')) {
            letters++;
        } else if (*p >= '0' && *p <= '9') {
            digits++;
        } else if (*p == ' ') {
            spaces++;
        }
    }
}

bool pravylneSlovo(const char *a){
    bool Slovo=false;
    size_t dovzhyna=strlen(a);
    if(dovzhyna==0){
        return false;
    }
    for(size_t i=0; i<dovzhyna; i++){
        if((a[i] >= 'a' && a[i] <= 'z') || (a[i] >= 'A' && a[i] <= 'Z')){
            Slovo = true;
        } 
        else if(a[i] >= '0' && a[i] <= '9'){
            Slovo = true;
        } 
        else{
            return false;
        }
    }
    return Slovo;
}

//ПУНКТИ МЕНЮ
void pokazatystat(const char *text, int count){
    int letters, digits, spaces;
    countChars(text, letters, digits, spaces);
    size_t dovzhyna=strlen(text);
    printf("Текст:      \"%s\"\n", text);
    printf("Символів:   %3d\n", (int)dovzhyna);
    printf("Слів:       %3d\n", count);
    printf("Літер:      %3d (%5.1f%%)\n", letters, letters * 100.0 / dovzhyna);
    printf("Цифр:       %3d (%5.1f%%)\n", digits, digits * 100.0 / dovzhyna);
    printf("Пробілів:   %3d (%5.1f%%)\n", spaces, spaces * 100.0 / dovzhyna);
}

void tablycyasliv(char **words, int count) {
    printf("+----+------------------+-------+\n");
    printf("| N  | Слово            | Довж. |\n");
    printf("+----+------------------+-------+\n");
    for (int i = 0; i < count; i++) {
        printf("| %2d | %-16s | %5d |\n", i + 1, words[i], (int)strlen(words[i]));
    }
    printf("+----+------------------+-------+\n");
    int maxDslova=(int)strlen(words[0]);
    int minDslova=(int)strlen(words[0]);
    int sumD=0;
    int maxDpos=0;
    int minDpos=0;
    for(int i=0; i<count; i++){
        if(maxDslova < (int)strlen(words[i]) ){
            maxDslova=(int)strlen(words[i]);
            maxDpos=i;
        }
        if(minDslova > (int)strlen(words[i]) ){
            minDslova=(int)strlen(words[i]);
            minDpos=i;
        }
        sumD+=(int)strlen(words[i]);
    }
    printf("Найдовше слово: %s (%d)\n", words[maxDpos], maxDslova);
    printf("Найкоротше слово: %s (%d)\n", words[minDpos], minDslova);
    printf("Середня довжина: %.2f\n", (double)sumD/count);
    char *sorted[128];
    for (int i = 0; i < count; i++) {
    sorted[i] = words[i];
    }
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (strcmp(sorted[j], sorted[j + 1]) > 0) {
                char *temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }
    printf("За абеткою: ");
    for (int i=0; i<count; i++){
        printf("%s ", sorted[i]);
    }
    printf("\n");
    char *naychastisheSlovo=sorted[0];
    int naybkilkist=0;
    for (int i=0; i<count; i++) {
        int kilkist=0;
        for (int j=0; j<count; j++) {
            if (strcmp(sorted[i], sorted[j]) == 0) kilkist++;
        }
        if (kilkist > naybkilkist) {
            naybkilkist=kilkist;
            naychastisheSlovo=sorted[i];
        }
    }
    printf("Найчастіше слово: %s (%d)\n", naychastisheSlovo, naybkilkist);
}

void zaminytySlovo(char *text, char **&words, int &count){
    char from[32];
    printf("Замінити слово: ");
    if (fgets(from, sizeof(from), stdin) != NULL) {
        if(strchr(from, '\n') == NULL){
            printf("Помилка: довжина тексту не повинна перевищувати 31 символу.\n");
            int ch;
            while ((ch=getchar()) !='\n' && ch != EOF);
            return;
        }
        from[strcspn(from, "\n")] = '\0';
    }
    if(!(pravylneSlovo(from))){
        printf("Помилка: текст має складатися тільки з латинських літер або цифр.\n");
        return;
    }
    char to[32];
    printf("На слово: ");
    if (fgets(to, sizeof(to), stdin) != NULL) {
        if(strchr(to, '\n') == NULL){
            printf("Помилка: довжина тексту не повинна перевищувати 31 символу.\n");
            int ch;
            while ((ch=getchar()) !='\n' && ch != EOF);
            return;
        }
        to[strcspn(to, "\n")] = '\0';
    }
    if(!(pravylneSlovo(to))){
        printf("Помилка: текст має складатися тільки з латинських літер або цифр.\n");
        return;
    }
    std::string zaminaRechennya=" " + std::string(text);
    zaminaRechennya[zaminaRechennya.length() - 1] = ' ';
    std::string target = " " + std::string(from) + " ";
    std::string noveSlovo = " " + std::string(to) + " ";
    size_t pos = 0;
    int zaminvyk = 0;
    while ((pos = zaminaRechennya.find(target, pos)) != std::string::npos) {
        zaminaRechennya.replace(pos, target.length(), noveSlovo);
        zaminvyk++;
        pos += noveSlovo.length() - 1;
    }
    zaminaRechennya.erase(0, 1);
    zaminaRechennya[zaminaRechennya.length() - 1] = '.';
    if(zaminaRechennya.length() > 255){
        printf("Помилка: довжина тексту не повинна перевищувати 255 символів.\n");
        return;
    }
    printf("Замін виконано: %d\n",zaminvyk);
    printf("Було:\t\"%s\"\n", text);
    strcpy(text, zaminaRechennya.c_str());
    printf("Стало:\t\"%s\"\n", text);
    printf("Нова довжина: %d\n", (int)strlen(text));
    freeWords(words, count);
    words=splitWords(text, count);
}

void porivnyatySlova(){
    char a[32];
    printf("Перше слово: ");
    if (fgets(a, sizeof(a), stdin) != NULL) {
        if(strchr(a, '\n') == NULL){
            printf("Помилка: довжина тексту не повинна перевищувати 31 символу.\n");
            int ch;
            while ((ch=getchar()) !='\n' && ch != EOF);
            return;
        }
        a[strcspn(a, "\n")] = '\0';
    }
    if(!(pravylneSlovo(a))){
        printf("Помилка: текст має складатися тільки з латинських літер або цифр.\n");
        return;
    }
    char b[32];
    printf("Друге слово: ");
    if (fgets(b, sizeof(b), stdin) != NULL) {
        if(strchr(b, '\n') == NULL){
            printf("Помилка: довжина тексту не повинна перевищувати 31 символу.\n");
            int ch;
            while ((ch=getchar()) !='\n' && ch != EOF);
            return;
        }
        b[strcspn(b, "\n")] = '\0';
    }
    if(!(pravylneSlovo(b))){
        printf("Помилка: текст має складатися тільки з латинських літер або цифр.\n");
        return;
    }
    printf("strcmp:");
    if(strcmp(a, b) < 0){
        printf(" -1 -> перше слово менше\n");
    }
    if(strcmp(a, b) == 0){
        printf(" 0 -> слова рівні\n");
    }
    if(strcmp(a, b) > 0){
        printf(" 1 -> перше слово більше\n");
    }
    std::string slovo1=a;
    std::string slovo2=b;
    printf("Рівні (==): ");
    if(slovo1 == slovo2){
        printf(" так \n");
    }
    else{
        printf(" ні \n");
    }
    if (slovo1.length() != slovo2.length()) {
        printf("Рівні без урахування регістру: ні\n");
    } else {
        size_t i;
        for (i = 0; i < slovo1.length(); i++) {
            if (tolower(slovo1[i]) != tolower(slovo2[i])) {
                break;
            }
        }
        if (i == slovo1.length()) {
            printf("Рівні без урахування регістру: так\n");
        } else {
            printf("Рівні без урахування регістру: ні\n");
        }
    }
    printf("Довжини: %d і %d\n", (int)slovo1.length(), (int)slovo2.length());
    std::string concat = slovo1 + " & " + slovo2;
    printf("Конкатенація: \"%s\" (%d)\n", concat.c_str(), (int)concat.length());
}

void analizSymvolu(const char *text){
    char c;
    char vvidsymvolu[3];
    printf("Введіть символ: ");
    if (fgets(vvidsymvolu, sizeof(vvidsymvolu), stdin) != NULL) {
        if(strchr(vvidsymvolu, '\n') == NULL){
            printf("Помилка: довжина символу не повинна перевищувати 1 символу.\n");
            int ch;
            while ((ch=getchar()) !='\n' && ch != EOF);
            return;
        }
        vvidsymvolu[strcspn(vvidsymvolu, "\n")] = '\0';
        if (strlen(vvidsymvolu) == 0) {
        printf("Помилка: символ не введено.\n");
        return;
        }
        c = vvidsymvolu[0];
    }
    printf("Символ: '%c'\n", c);
    unsigned char unsignedC = (unsigned char)c;
    printf("Код: %d (hex 0x%x, oct 0%o, bin ", unsignedC, unsignedC, unsignedC);
    for(int bit=7; bit>=0; bit--){
        printf("%d", (unsignedC >> bit) & 1);
    }
    printf(")\n");
    if (isupper(unsignedC)){
        printf("Тип: велика літера\n");
        printf("Інший регістр: '%c'\n", (char)tolower(unsignedC));
    }
    else if(islower(unsignedC)){
        printf("Тип: мала літера\n");
        printf("Інший регістр: '%c'\n", (char)toupper(unsignedC));
    }
    else if(isdigit(unsignedC)){
        printf("Тип: цифра\n");
    }
    else if(isspace(unsignedC)){
        printf("Тип: пробіл\n");
    }
    else{
        printf("Тип: інший символ\n");
    }
    printf("Наступний символ: '%c'\n", (char)(unsignedC+1));
    int kilkSymvolu=0;
    int pershaPos=-1;
    for(int i = 0; text[i] != '\0'; i++){
        if(text[i]==c){
            kilkSymvolu++;
            if(pershaPos == -1){
                pershaPos=i+1;
            }
        }
    }
    printf("Входжень у тексті: ");
    if(kilkSymvolu==0){
        printf("у тексті не зустрічається\n");
        return;
    }
    else{
        printf("%d", kilkSymvolu);
        printf(", перше на позиції %d\n", pershaPos);
    }
}

void noveRechennya(char *text, char **&words, int &count){
    std::string word;
    std::string noveRech="";
    int prochytanoSliv=0;
    printf("Введіть речення (крапка після останнього слова):\n");
    while(std::cin >> word){
        if(prochytanoSliv>0){
            noveRech+= " ";
        }
        noveRech+=word;
        prochytanoSliv++;
        if(word[word.length() - 1] == '.') {
        break;
        }
    }
    int ch;
    while((ch =getchar()) != '\n' && ch != EOF);
    if(noveRech.length() > 255){
        return;
    }
    if(!pravylniyvvid(noveRech.c_str())){
        printf("Помилка: текст має складатися з латинських літер, цифр\nі пробілів та завершуватися крапкою.\n");
        return;
    }
    strcpy(text, noveRech.c_str());
    printf("Прочитано слів: %d\n", prochytanoSliv);
    printf("Новий текст: \"%s\"\n", text);
    printf("Довжина: %d\n", (int)strlen(text));
    freeWords(words, count);
    words = splitWords(text, count);
}

int main(){
    char text[256];
    printf("Введіть текст (до 255 символів, крапка в кінці):\n");
    if (fgets(text, sizeof(text), stdin) != NULL) {
        if(strchr(text, '\n') == NULL){
            printf("Помилка: довжина тексту не повинна перевищувати 255 символів.\n");
            return 0;
        }
        text[strcspn(text, "\n")] = '\0';
    }
    if(!pravylniyvvid(text)){
        printf("Помилка: текст має складатися з латинських літер, цифр\nі пробілів та завершуватися крапкою.\n");
        return 0;
    }
    
    int count=0;
    char **words = splitWords(text, count);
    int ch;
    int punkt=-1;

    do{
    printf("Меню\nПункт\tОперація\n");
    printf("1\tПоказати текст і статистику\n");
    printf("2\tТаблиця слів\n");
    printf("3\tЗамінити слово\n");
    printf("4\tПорівняти два слова\n");
    printf("5\tІнформація про символ\n");
    printf("6\tВвести нове речення\n");
    printf("0\tВийти\n");
    printf("Ваш вибір: ");
    if(scanf("%d", &punkt)==0){
        printf("Помилка: введіть номер пункту меню.\n");
        while((ch=getchar()) !='\n' && ch != EOF);
        continue;
    }
    while((ch=getchar()) !='\n' && ch != EOF);
    switch(punkt){
        case 1:
            pokazatystat(text, count);
            break;
        case 2:
            tablycyasliv(words, count);
            break;
        case 3:
            zaminytySlovo(text, words, count);
            break;
        case 4:
            porivnyatySlova();
            break;
        case 5: 
            analizSymvolu(text);
            break;
        case 6:
            noveRechennya(text, words, count);
            break;
        case 0:
            break;
        default:
            printf("Помилка: пункту %d немає в меню.\n",punkt);
    }
}   
    while(punkt !=0);
    freeWords(words, count);
    return 0;
}