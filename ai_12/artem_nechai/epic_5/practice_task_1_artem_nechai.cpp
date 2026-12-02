/*
Редактор текстового повідомлення
Нечай Артем
ШІ-12
*/
#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

bool is_text_valid(char *text) {
    bool is_punct = false;
    bool is_word = false;

    int i = 0;
    while (*(text+i) != '\0') {
        unsigned char c = *(text+i);

        if (is_word == false && isalpha(c))
            is_word = true;

        if (!(isdigit(c) || isalpha(c) || isspace(c))) {
            if (c == '.') {
                is_punct = true;
                break;
            } else {
                return false;
            }
        }

        ++i;
    }

    if (is_punct && is_word) {
        *(strchr(text, '.')+1) = '\0';
        return true;
    }

    return false;
}


void countChars(const char *text, int &letters, int &digits, int &spaces) {
    letters = 0;
    digits = 0;
    spaces = 0;

    int i = 0;
    unsigned char c;
    do {
        c = *(text+(i++));

        if (isalpha(c))
            ++letters;
        if (isdigit(c))
            ++digits;
        if (isspace(c))
            ++spaces;
    } while (c != '.');
}


char **splitWords(const char *text, int &count) {
    char** words = nullptr;
    count = 0;

    const char *delims = " .";
    char text_copy[256];
    strcpy(text_copy, text);
    char *word_ptr = strtok(text_copy, delims);

    while (word_ptr != NULL) {
        int length = (int)strlen(word_ptr);
        
        char** words1 = new char*[count+1];
        for (int i = 0; i < count; ++i)
            words1[i] = words[i];
        words1[count] = new char[255];

        delete[] words;
        words = words1;

        memcpy(words[count], word_ptr, length);
        words[count++][length] = '\0';

        word_ptr = strtok(NULL, delims);
    }

    return words;
}


void freeWords(char **&words, int &count) {
    for (int i = 0; i < count; ++i) {
        delete[] words[i];
    }
    delete[] words;
    count = 0;
}


void menu_show_text_and_statistics(char* text, int count) {
    int text_len = strlen(text);

    int chars_count, digits_count, spaces_count;    
    countChars(text, chars_count, digits_count, spaces_count);
    
    float chars_percentage = 100.f * chars_count / text_len;
    float digits_percentage = 100.f * digits_count / text_len;
    float spaces_percentage = 100.f * spaces_count / text_len; 

    printf("Текст:\t \"%s\"\n", text);
    printf("Символів: %5d\n", text_len);
    printf("Слів: %9d\n", count);
    printf("Літер: %8d (%5.1f%%)\n", chars_count, chars_percentage);
    printf("Цифр: %9d (%5.1f%%)\n", digits_count, digits_percentage);
    printf("Пробілів: %5d (%5.1f%%)\n", spaces_count, spaces_percentage);
}


void menu_table_words(char *text, char** words, int count) {
    int longest_word_id;
    int longest_word_length = 0;
    int shortest_word_id;
    int shortest_word_length = 256;
    int total_length = 0;

    for (int i = 0; i < count; ++i) {
        int length = strlen(words[i]);

        if (length > longest_word_length) {
            longest_word_length = length;
            longest_word_id = i;
        }
        if (length < shortest_word_length) {
            shortest_word_length = length;
            shortest_word_id = i;
        }

        total_length += length;
    }

    float average_length = (float)total_length / count;


    printf("+----+-----------------+-------+\n");
    printf("| N  | Слово           | Довж. |\n");
    printf("+----+-----------------+-------+\n");

    for (int i = 0; i < count; ++i)
        printf("| %2d | %-15s | %5zu |\n", i+1, words[i], strlen(words[i]));

    printf("+----+-----------------+-------+\n");

    printf("Найдовше слово: %s (%d)\n", words[longest_word_id], longest_word_length);
    printf("Найкоротше слово: %s (%d)\n", words[shortest_word_id], shortest_word_length);
    printf("Середня довжина: %.2f\n", average_length);


    char** words_sorted = new char*[count];
    for (int i = 0; i < count; ++i)
        words_sorted[i] = words[i];
    for (int i = 0; i < count - 1; ++i)
        for (int j = 0; j < count - 1 - i; ++j)
            if (strcmp(words_sorted[j], words_sorted[j+1]) > 0) {
                char* t = words_sorted[j];
                words_sorted[j] = words_sorted[j+1];
                words_sorted[j+1] = t;
            }

    int most_popular_word_id = 0;
    int most_popular_word_count = 1;
    int current_word_count = 1;
    for (int i = 1; i < count; ++i) {
        if (strcmp(words_sorted[i], words_sorted[i-1]) == 0) {
            ++current_word_count;
        } else {
            current_word_count = 1;
        }
        if (current_word_count > most_popular_word_count) {
            most_popular_word_count = current_word_count;
            most_popular_word_id = i;
        }
    }

    printf("За абеткою:");
    for (int i = 0; i < count; ++i)
        printf(" %s", words_sorted[i]);
    printf("\nНайчастіше слово: %s (%d)\n", words_sorted[most_popular_word_id], most_popular_word_count);

    delete[] words_sorted;
}


void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}


bool is_input_valid(char* arr, int arr_size) {
    if (fgets(arr, arr_size, stdin) == nullptr) {
        // Якщо помилка, або вихід з програми
        if (feof(stdin)) {
            return false;
        }
        clearerr(stdin);
    }


    size_t length = strlen(arr);
    if (length > 0 && arr[length-1] == '\n') {
        arr[length-1] = '\0';
    } else {
        // Ввід завеликий
        clear_input();
        return false;
    }
    return true;
}


bool input_word(char *word) {
    while (true) {
        if (is_input_valid(word, 32) == false) {
            return false;
        }

        bool success = true;
        int i = 0;
        while (word[i] != '\0') {
            if (isalnum((unsigned char)word[i]) == false) {
                success = false;
                break;
            }
            ++i;
        }

        if (success) return true;
        printf("Помилка: слово має складатися лише з літер та цифр, введіть інше: ");
    }
}


bool is_side_valid(char c) {
    return isalnum((unsigned char)c) == false;
}


void menu_replace_word(char* text, char **&words, int &count) {
    printf("Замінити слово: ");

    string result(text);
    size_t pos = 0;
    char word_to_replace[32];
    while (true) {
        if (input_word(word_to_replace) == false) {
            return;
        }

        bool success = true;
        string check = word_to_replace;
        pos = 0;
        while (true) {
            pos = result.find(check, pos);
            if (pos == string::npos) {
                success = false;
                break;
            } else {
                bool left_ok = (pos == 0) || is_side_valid(result[pos-1]);
                size_t pos_end = pos + strlen(word_to_replace);
                bool right_ok = (pos_end == result.size()) || is_side_valid(result[pos_end]);
                success = left_ok && right_ok;
                if (success) {
                    break;
                } else {
                    pos += check.size();
                }
            }
        }
        if (success) {
            break;
        } else {
            printf("Даного слова немає в тексті, введіть інше: ");
        }
    }

    char word_to_add[32];
    printf("На слово: ");
    if (input_word(word_to_add) == false) {
        return;
    }
 
    int changes_count = 0;
    string word_old(word_to_replace);
    string word_new(word_to_add);
    pos = 0;
    while ((pos = result.find(word_old, pos)) != string::npos) {
        bool left_ok = (pos == 0) || is_side_valid(result[pos-1]);
        size_t pos_end = pos + word_old.size();
        bool right_ok = (pos_end == result.size()) || is_side_valid(result[pos_end]);

        if (left_ok && right_ok) {
            result.replace(pos, word_old.size(), word_new); 
            pos += word_new.size();
            ++changes_count;
        } else {
            pos += word_old.size();
        }
    }

    if (result.size() > 255) {
        printf("Помилка: неможливо замінити слово, після заміни текст буде завеликий.\n");
        return;
    }

    printf("Замін виконано: %d\n", changes_count);
    printf("Було:  \"%s\"\n", text);
    strcpy(text, result.c_str());
    printf("Стало: \"%s\"\n", text);
    printf("Нова довжина: %zu\n", strlen(text));

    freeWords(words, count);
    words = splitWords(text, count);
}



bool is_lower_equal(char* word1, char* word2) {
    if (strlen(word1) != strlen(word2)) return false;

    while (*word1 != '\0' && *word2 != '\0') {
        if (tolower((unsigned char)(*word1)) != tolower((unsigned char)(*word2)))
            return false;
        ++word1;
        ++word2;
    }

    return true;
}


void menu_compare_two_words() {
    char word1[256];
    char word2[256];

    printf("Перше слово: ");
    if (input_word(word1) == false) return;
    printf("Друге слово: ");
    if (input_word(word2) == false) return;

    int result = strcmp(word1, word2);
    
    if (result < 0) {
        printf("str cmp: -1 -> перше слово менше\n");
    } else if (result > 0) {
        printf("str cmp: 1 -> перше слово більше\n");
    } else {
        printf("str cmp: 0 -> слова ідентичні\n");
    }

    string word1_str(word1);
    string word2_str(word2);
    if (word1_str == word2_str)
        printf("Рівні (==): так\n");
    else
        printf("Рівні (==): ні\n");

    if (is_lower_equal(word1, word2)) {
        printf("Рівні без урахування регістру: так\n");
    } else {
        printf("Рівні без урахування регістру: ні\n");
    }

    int word1_len = strlen(word1);
    int word2_len = strlen(word2);
    printf("Довжини: %d і %d\n", word1_len, word2_len);
    printf("Конкатенація: \"%s\" (%d)\n", (word1_str + " & " + word2_str).c_str(), word1_len + 3 + word2_len);
}



void menu_letter_information(char* text) {
    char symbol;

    printf("Введіть символ: ");
    scanf("%c", &symbol);
    clear_input();

    printf("Символ: \'%c\'\n", symbol);

    unsigned char symbol_un = (unsigned char)symbol;
    unsigned int symbol_int = symbol_un;
    printf("Код: %u (hex 0x%X, oct 0%o, bin ", symbol_int, symbol_int, symbol_int);
    for (int i = 7; i >= 0; --i) {
        int bit = (symbol_un >> i) & 1;
        printf("%d", bit);
    }
    printf(")\n");

    if (islower(symbol_un)) {
        printf("Тип: мала літера\n");
        printf("Інший регістр: \'%c\'\n", toupper(symbol_un));
    } else if (isupper(symbol_un)) {
        printf("Тип: велика літера\n");
        printf("Інший регістр: \'%c\'\n", tolower(symbol_un));
    } else if (isdigit(symbol_un)) {
        printf("Тип: цифра\n");
    } else if (isspace(symbol_un)) {
        printf("Тип: пробільний символ\n");
    } else {
        printf("Тип: крапка\n");
    }

    printf("Наступний символ: \'%c\'\n", symbol_un+1);

    int n = 0;
    int first_pos;
    char* text_start = text;
    while (*text != '\0') {
        if (*text == symbol && n++ == 0)
            first_pos = text - text_start;
        ++text;
    }

    if (n == 0) {
        printf("У тексті не зустрічається.\n");
    } else {
        printf("Входжень у тексті: %d, перше на позиції %d\n", n, first_pos + 1);
    }
}



bool try_input_new_text(char* text_new, int &words_count) {
    char word[256];
    size_t used = 0;
    words_count = 0;

    while (cin >> word) {
        size_t word_length = strlen(word);
        bool is_end_dot = word_length > 0 && word[word_length - 1] == '.';

        size_t add_space = (used == 0) ? 0 : 1;
        if (used + add_space + word_length >= 255) {
            cin.clear();
            cin.ignore(256, '\n');
            return false;
        }

        if ((is_end_dot && word_length == 1) == false) {
            if (add_space == 1) 
                text_new[used++] = ' ';
                
            ++words_count;
        }
        
        memcpy(text_new + used, word, word_length);
        used += word_length;
        text_new[used] = '\0';

        if (is_end_dot) {
            cin.ignore(256, '\n');
            return true;
        }
    }

    return false;
}


void menu_input_new_sentence(char* text, char **&words, int &count) {
    char text_new[256];
    int words_count;

    if (try_input_new_text(text_new, words_count)) {
        if (is_text_valid(text_new)) {
            strcpy(text, text_new);
            freeWords(words, count);
            words = splitWords(text, count);
            printf("Прочитано слів: %d\nНовий текст: \"%s\"\nДовжина: %zu\n", words_count, text, strlen(text));
        } else {
            printf("Помилка: текст має складатися з латинських літер, цифр \n і пробілів та завершуватися крапкою.");
        }
    } else {
        printf("Помилка: речення завелике.\n");
    }
}




int main() {
    char text[256];

    printf("Введіть текст (до 255 символів, крапка в кінці):\n");

    if (is_input_valid(text, sizeof(text)) == false) {
        printf("Помилка: ввід завеликий\n");
        return 0;
    }
    if (is_text_valid(text) == false) {
        printf("Помилка: текст має складатися з латинських літер, цифр \n і пробілів та завершуватися крапкою.\n");
        return 0;
    }

    int count;
    char **words = splitWords(text, count);



    bool menu = true;
    while (menu) {
        printf("\n");
        printf( "Пункт   Операція\n"
                "1       Показати текст і статистику\n"
                "2       Таблиця слів\n"
                "3       Замінити слово\n"
                "4       Порівнювати два слова\n"
                "5       Інформація про символ\n"
                "6       Ввести нове речення\n"
                "0       Вийти\n");

        int n;
        // Введення пункту
        while (true)
        {
            char full_input[256];

            printf("Ваш вибір: ");
            
            // Отримання вводу, і якщо його нема, то завершити програму
            if (fgets(full_input, sizeof(full_input), stdin) == NULL) {
                menu = false;
                break;
            } 

            char *end_ptr;
            n = strtol(full_input, &end_ptr, 10);

            // Перевірка чи це взагалі число, чи після нього нема ніяких приписок: 123abc
            if (end_ptr == full_input || 
                (*end_ptr != ' ' && *end_ptr != '\t' && *end_ptr != '\n' && *end_ptr != '\0'))
            {
                printf("Помилка: введіть номер пункту меню.\n");
            }
            else if (n < 0 || n > 6) {
                printf("Помилка: пункту %d немає в меню.\n", n);
            } else {
                break;
            }
        }
        
        printf("\n");

        if (n == 1) {
            menu_show_text_and_statistics(text, count);
        } else if (n == 2) {
            menu_table_words(text, words, count);
        } else if (n == 3) {
            menu_replace_word(text, words, count);
        } else if (n == 4) {
            menu_compare_two_words();
        } else if (n == 5) {
            menu_letter_information(text);
        } else if (n == 6) {
            menu_input_new_sentence(text, words, count);
        } else {
            menu = false;
        }
    }

    freeWords(words, count);

    return 0;
}