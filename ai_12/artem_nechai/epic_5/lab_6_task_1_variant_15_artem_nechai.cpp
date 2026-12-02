/*
Лабораторна робота N6, Варіант 15
Нечай Артем
ШІ-12
*/
#include <iostream>
#include <cstring>

using namespace std;

void addWord(const char* text, char words[][256], int *words_individual_count, int word_start, int word_end, int &words_count) {
    // Записуємо знайдене слово в масив слів
    int word_size = 0;
    for (int i = word_start; i < word_end; ++i)
        words[words_count][word_size++] = text[i];

    words[words_count][word_size] = '\0';
    
    // Шукаємо чи нема такого самого слова серед уже знайдених
    bool is_new = true;
    for (int i = 0; i < words_count; ++i) {
        if (strcmp(words[words_count], words[i]) == 0) {
            ++words_individual_count[i];
            is_new = false;
            break;
        }
    }

    // Якщо слово нове, то зберігаємо в масиві words, записуємо його кількість
    if (is_new)
        words_individual_count[words_count++] = 1;
}

void printMostUsed(const char* text) {
    char words[128][256];
    int words_individual_count[128];
    int words_count = 0;
    int word_start = -1;

    // Пошук слів
    int i = 0;
    for (i; text[i] != '.' && text[i] != '\0'; ++i) {
        if (text[i] == ' ' || text[i] == '\n') {
            if (word_start != -1) {
                addWord(text, words, words_individual_count, word_start, i, words_count);
                word_start = -1;
            }
        } else if (word_start == -1) {
            word_start = i;
        }
    }

    // Додаємо слово що йде останнім перед \0
    if (word_start != -1)
        addWord(text, words, words_individual_count, word_start, i, words_count);

    // Пошук найчастішого слова
    int most_used_count = 0;
    int most_used_id = 0;
    for (int i = 0; i < words_count; ++i) {
        if (words_individual_count[i] > most_used_count) {
            most_used_count = words_individual_count[i];
            most_used_id = i;
        }
    }

    if (most_used_count != 0)
        printf("Найчастіше слово в рядку: %s - його кількість = %d\n", words[most_used_id], words_individual_count[most_used_id]);
}

int main() {
    char text[256];

    puts("Введіть текст:");
    fgets(text, sizeof(text), stdin);

    printMostUsed(text);

    return 0;
}