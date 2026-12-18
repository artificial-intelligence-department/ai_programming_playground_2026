/*
Редактор текстового повідомлення
Перерва Олександр
ШІ-11
*/
#include <iostream>
#include <string>
#include <cstdio>
#include <cstring>
#include <cctype>

using namespace std;

char **splitWords(const char *text, int &count, int &n){
    char **words = new char*[count+1];
    char copy[count+1];
    strcpy(copy, text);
    char *t = strtok(copy, " ");
    while(t != NULL){
        words[n] = new char[strlen(t) + 1];
        strcpy(words[n], t);
        n++;
        t = strtok(NULL, " ");
    }
    char* last = words[n - 1];
    int am = strlen(last);
    last[am - 1] = '\0';
    return words;
}

void countChars(const char *text, int &letters, int &digits, int &spaces){
    for(int i = 0; i <strlen(text); i++){
        if((isalpha(*(text+i)))){
            letters++;
            continue;
        }
        if(isdigit(*(text+i))){
            digits++;
            continue;
        }
        if(isspace(*(text+i))){
            spaces++;
            continue;
        }
    }
}
void freeWords(char **&words, int &count){
    for(int i = 0; i < count; i++){
        delete[] words[i];
    }
    delete[] words;
    words = nullptr;
    count = 0;
}
void showText(char text[], int text_length, int wordCount){
    printf("Текст:   \"%s\"\n", text);
    int letters = 0, digits = 0, spaces = 0;
    countChars(text, letters, digits, spaces);
    float lettersPer = (float)letters / text_length * 100;;
    float digitsPer = (float)digits / text_length * 100;
    float spacesPer = (float)spaces / text_length * 100;;
    printf("Символів:%4d\n", text_length);
    printf("Слів:%8d\n", (wordCount));
    printf("Літер:%7d (%.1f%%)\n", letters, lettersPer);
    printf("Цифр:%8d (%.1f%%)\n", digits, digitsPer);
    printf("Пробілів:%4d (%.1f%%)\n", spaces, spacesPer);
}

void wordTable(char **&words, int wordCount){
    printf("+----+--------------------+-------+\n| N  | %-24s|  Довж.|\n+----+--------------------+-------+\n", "Слово");
    int length_0 = strlen(words[0]);
    int min = length_0, max = length_0, sum = 0, count = 0, max_index = 0, min_index = 0, max_repeat = 0, max_r_index = 0;
    for(int i = 0; i < wordCount; i++){
        int length_i = strlen(*(words+i));
        if(length_i < min){
            min = length_i;
            min_index = i;
        } else if(length_i > max){
            max = length_i;
            max_index = i;
        }
        sum+=length_i;
        count++;
    }
    float average = (float)sum / count;
    char **copyWords = new char*[wordCount + 1];
    for(int i = 0; i < wordCount; i++){
        *(copyWords + i) = new char[strlen(*(words + i))+1];
        strcpy(*(copyWords + i), *(words + i));
    }
    for(int i = 0; i < wordCount - 1; i++){
        int first_index = i;
        for(int j = i + 1; j < wordCount; j++){
            if(strcmp(*(copyWords + j), *(copyWords + first_index)) < 0){
                first_index = j;
            }
        }
        if(first_index != i){
            char *k = *(copyWords + i);
            *(copyWords + i) = *(copyWords + first_index);
            *(copyWords + first_index) = k;
        }
    }
    for(int i = 0; i < wordCount - 1; i++){
        int repeat = 1;
        for(int j = i + 1; j < wordCount; j++){
            if(strcmp(*(words + i), *(words + j)) == 0) repeat++;
        }
        if(repeat > max_repeat){
            max_repeat = repeat;
            max_r_index = i;
        } 
    }
    for(int i = 0; i < wordCount; i++){
        printf("|%3d | %-19s|%7zu|\n", i+1, *(words+i), strlen(*(words+i)));
    }
    printf("+----+--------------------+-------+\n");
    printf("Найдовше слово: %s (%d)\n", words[max_index], max);
    printf("Найкоротше слово: %s (%d)\n", words[min_index], min);
    printf("Середня довжина: %.2f\n", average);
    printf("За абеткою:");
    for(int i = 0; i < wordCount; i++){
        printf(" %s", *(copyWords + i));
    }
    printf("\n");
    printf("Найчастіше слово: %s (%d)\n", words[max_r_index], max_repeat);
    for(int i = 0; i < wordCount; i++){
        delete[] copyWords[i];
    }
    delete[] copyWords;
    copyWords = nullptr;
}
char* changeWord(char text[], int &text_length){
    char from[32], to[32];
    string string_text(text);
    printf("Замінити слово: ");
    if(scanf("%31s", from) != 1){
        printf("Помилка вводу\n");
        return text;
    }
    printf("На слово: ");
    if(scanf("%31s", to) != 1){
        printf("Помилка вводу\n");
        return text;
    }
    int pos = 0;
    int count = 0;
    while((string_text.find(from, pos) != string::npos) && ((string_text[string_text.find(from, pos) + strlen(from)] == ' ') || (string_text[string_text.find(from, pos) + strlen(from)] == '.'))){
        pos = string_text.find(from, pos);
        string_text.replace(pos, strlen(from), to, strlen(to));
        pos+=strlen(to);
        count++;
    }
    if(string_text.length() > 255){
        printf("Помилка: занадто велике речення\n");
        return text;
    }
    if(count == 0){
        printf("Слово не знайдене\n");
        return text;
    }
    printf("Замін виконано: %d\n", count);
    printf("Було: \"%s\"\n", text);
    text_length = string_text.length();
    for(int i = 0; i < string_text.length(); i++){
        text[i] = string_text[i];
    }
    text[text_length] = '\0';
    printf("Стало: \"%s\"\n", text);
    printf("Нова довжина: %d\n", text_length);
    return text;
}

void charInfo(char text[], int text_length){
    char c;
    printf("Введіть символ: ");
    if(scanf(" %c", &c) != 1){
        printf("Помилка вводу\n");
        return;
    }
    int c_int = (int)c;
    char bin[100];
    int count = 0;
    if(c == 0){
        bin[count++] = '0';
        c_int /= 2;
    } else{
        int bit_start = 7;
        while(bit_start > 0 && !((c >> bit_start) & 1)){
            bit_start--;
        }
        for(int i = bit_start; i >=0; i--){
            if(((c>>i) & 1)){
                bin[count++] = '1';
            }
            else{
                bin[count++] = '0';
            }
        }
    bin[count++] = '\0';
    int count_c = 0;
    int first_c;
    for(int i = 0; i < text_length; i++){
        if(c == text[i]){
            if(count_c++ == 0) first_c = i+1;
        }
    }
    printf("Символ: \'%c\'\n", c);
    printf("Код: %d (hex %#x, oct %#o, bin %s)\n", c, c, c, bin);
    printf("Тип: ");
    if(isalpha(c)){
        if(c >= 'a' && c <= 'z'){
           printf("мала літера\n"); 
           printf("Інший регістр: \'%c\'\n", toupper(c));
        } else if(c >= 'A' && c <= 'Z'){
           printf("велика літера\n"); 
           printf("Інший регістр: \'%c\'\n", tolower(c));
        }  
    } else if(isdigit(c)){
        printf("цифра\n");
      } else if(isspace(c)){
        printf("пробіл\n");
      } else{
        printf("інший тип символу\n");
      }
    printf("Наступний символ: \'%c\'\n", c+1);
    if(count_c == 0){
        printf("Символ не знайдено\n");
    } else{
        printf("Входжень у текст: %d, перше на позиції %d\n", count_c, first_c);
        }
    }
}

void compareWords(){
    char a[32], b[32];
    printf("Перше слово: ");
    if(scanf("%31s", a) != 1){
        printf("Помилка вводу\n");
        return;
    }
    printf("Друге слово: ");
    if(scanf("%31s", b) != 1){
        printf("Помилка вводу\n");
        return;
    }
    string string_a(a), string_b(b);
    int str_compare = strcmp(a,b);
    bool isEqual = true;
    if(string_a.length() == string_b.length()){
       for(int i = 0; i < string_a.length(); i++){
        char a_i = string_a[i];
        char b_i = string_b[i];
        if(tolower(a_i) != tolower(b_i)){
            isEqual = false;
            break;
        }
        } 
    } else isEqual = false;
    char *con = strcat(a, " & ");
    con = strcat(con, b);
    int con_length = strlen(con);
    if(str_compare < 0){
        printf("strcmp: -1 -> перше слово менше\n");
    } else if(str_compare == 0){
        printf("strcmp: 0 -> слова рівні\n");
    } else if(str_compare > 0){
        printf("strcmp: 1 -> перше слово більше\n");
    }
    if(string_a == string_b){
        printf("Рівні (==): так\n");
    } else{
        printf("Рівні (==): ні\n");
    }
    if(isEqual) printf("Рівні без урахування регістру: так\n");
    else printf("Рівні без урахування регістру: ні\n");
    printf("Довжини: %zu i %zu\n", string_a.length(), string_b.length());
    printf("Конкатенація: \"%s\" (%d)\n", con, con_length);
    
}

char* newSentence(char text[], int &text_length, char **&words, int &wordCount){
    int read = 0;
    char newWord[256];
    char sentDone[256] = {};
    bool isDot = false;
    while(cin>>newWord){
        read++;
        int sent_length = strlen(newWord);
        bool dot = false;
        if(sent_length > 0 && newWord[sent_length-1] == '.'){
            dot = true;
        }
        int now_length = strlen(sentDone);
        int added_length ;
        if(now_length > 0){
            added_length = sent_length + 1;
        }
        else{
            added_length = sent_length;
        }
        if(now_length + added_length > 255){
            printf("Помилка: занадто великий текст\n");
            return text;
        }
        if(now_length > 0){
            strcat(sentDone, " ");
        }
        strcat(sentDone, newWord);
        if(dot){
            isDot = true;
            break;
            }
     }
        int done_length = strlen(sentDone);
        if(!isDot || done_length <= 1){
            printf("Помилка: речення закінчується крапкою\n");
            return text;
        }
        for(int i = 0; i < done_length; i++){
            char k = sentDone[i];
            bool check = (isdigit(k) || isalpha(k) || isspace(k) || (k == '.' && i == done_length -1));
            if(!check){
                printf("Помилка: текст складається з латинських тіер, цифр, пробілів, крапки\n");
                return text;
            }
        }
    strcpy(text, sentDone);
    text_length = done_length;
    freeWords(words, wordCount);
    words = splitWords(text, text_length, wordCount);
    printf("Прочитано слів: %d\n", read);
    printf("Новий текст: \"%s\"\n", text);
    printf("Довжина: %d\n", text_length);
    return text;
}
int main(){
    char text[256];
    printf("Введіть текст (до 255 символів, крапка в кінці): ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';
    int text_length = strlen(text);
    if(text[text_length - 1] != '.' || text_length == 1){
        printf("Помилка: текст має складатися з латинських літер, цифр і пробілів та завершується крапкою.\n");
        return 1;
    }
    for(int i = 0; i < text_length; i++){
        if(!(text[i] >= '0' && text[i] <= '9') && !(text[i] >= 'a' && text[i] <= 'z') && !(text[i] >= 'A' && text[i] <= 'Z') && (text[i] != '.') && (text[i] != ' ')){
            printf("Помилка: текст має складатися з латинських літер, цифр і пробілів та завершується крапкою.\n");
            return 1;
        }
    }
    int wordCount = 0;
    char** words = splitWords(text, text_length, wordCount);
    bool exit = false;
    int menuOption;
    do{
        printf("================================================\nВиберіть пункт меню:\n1 - Показати текст і статистику\n2 - Таблиця слів\n3 - Замінити слово"
               "\n4 - Порівняти два слова\n5 - Інформація про сивол\n6 - Ввести нове речення\n0 - Вихід з програми\nВаш вибір: ");
        scanf("%d", &menuOption);
        switch(menuOption){
            case(1):
                showText(text, text_length, wordCount);
                break;
            case(2):
                wordTable(words, wordCount);
                break;
            case(3):
                strcpy(text, changeWord(text, text_length));
                freeWords(words, wordCount);
                words = splitWords(text, text_length, wordCount);
                break;
            case(4):
                compareWords();
                break;
            case(5):
                charInfo(text, text_length);
                break;
            case(6):
                strcpy(text,newSentence(text, text_length, words, wordCount));
                break;
            case(0):
                freeWords(words, wordCount);
                exit = true;
                break;
            default:
                cout<<"Помилка"<<endl;
                break;

        }


    } while(!exit);
}