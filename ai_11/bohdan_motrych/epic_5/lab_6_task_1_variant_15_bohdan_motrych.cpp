#include <cctype>
#include <cstring>
#include <iostream>
#include <string>

int main() {
    const std::size_t MAX_LEN = 255;
    const int MAX_WORDS = 128;

    std::string line;
    std::cout << "Введіть текст: ";
    if (!std::getline(std::cin, line)) {
        return 1;
    }

    if (line.size() > MAX_LEN) {
        std::cout << "Ввід перевищує 255 символів; Обрізання стрічки.\n";
        line.resize(MAX_LEN);
    }

    if (!line.empty() && line.back() == '.') {
        line.pop_back();
    }

    std::string words[MAX_WORDS];
    int counts[MAX_WORDS] = {0};
    int unique_count = 0;

    std::size_t i = 0;
    while (i < line.size()) {
        while (i < line.size() && std::isspace(static_cast<unsigned char>(line[i]))) {
            ++i;
        }
        if (i >= line.size()) {
            break;
        }

        std::size_t start = i;
        while (i < line.size() && !std::isspace(static_cast<unsigned char>(line[i]))) {
            ++i;
        }

        std::string token = line.substr(start, i - start);
        if (!token.empty() && token.back() == '.') {
            token.pop_back();
        }
        if (token.empty()) {
            continue;
        }

        int found = -1;
        for (int j = 0; j < unique_count; ++j) {
            if (std::strcmp(words[j].c_str(), token.c_str()) == 0) {
                found = j;
                break;
            }
        }

        if (found != -1) {
            ++counts[found];
        } else if (unique_count < MAX_WORDS) {
            words[unique_count] = token;
            counts[unique_count] = 1;
            ++unique_count;
        }
    }

    if (unique_count == 0) {
        std::cout << "Слів не знайдено.\n";
        return 0;
    }

    int max_count = counts[0];
    for (int j = 1; j < unique_count; ++j) {
        if (counts[j] > max_count) {
            max_count = counts[j];
        }
    }

    std::cout << "Найчастіші слова ( Кількість разів: " << max_count << "):\n";
    for (int j = 0; j < unique_count; ++j) {
        if (counts[j] == max_count) {
            std::cout << " - " << words[j] << '\n';
        }
    }

    return 0;
}