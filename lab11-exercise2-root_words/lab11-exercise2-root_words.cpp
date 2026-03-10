// File: root_words.cpp
#include <cstdio>
#include <cstring>
#include <iostream>
#include <clocale>  //  Добавлено для setlocale

using namespace std;

#define MAX_WORDS 50
#define MAX_LEN 26

int main() {
    setlocale(LC_ALL, "Russian");

    // --- 1. Чтение данных из файла ---
    FILE* fin = nullptr;
    errno_t err = fopen_s(&fin, "input.txt", "r");  //  Исправлено: &fin, 3 аргумента
    if (err != 0 || fin == NULL) {
        printf("Ошибка: не удалось открыть input.txt\n");
        // Создадим файл для теста, если нет
        fopen_s(&fin, "input.txt", "w");  //  Исправлено
        if (fin) {
            fprintf(fin, "код кодировка кодить программа программист\n");
            fclose(fin);
        }
        fopen_s(&fin, "input.txt", "r");  //  Исправлено
    }

    char words[MAX_WORDS][MAX_LEN];
    int count = 0;

    // Чтение слов через fscanf_s
    //  Для fscanf_s с %s нужно указывать размер буфера
    while (!feof(fin) && count < MAX_WORDS) {
        if (fscanf_s(fin, "%25s", words[count], (unsigned)MAX_LEN) == 1) {  //  Добавлен размер буфера
            count++;
        }
        else {
            break;
        }
    }
    fclose(fin);

    if (count == 0) {
        printf("Файл пуст.\n");
        return 0;
    }

    printf("Прочитано слов: %d\n", count);

    // --- 2. Логика поиска корневых слов ---
    bool is_root[MAX_WORDS] = { false };
    int root_count[MAX_WORDS] = { 0 };

    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            if (i == j) continue;
            if (strlen(words[i]) < strlen(words[j])) {
                if (strncmp(words[i], words[j], strlen(words[i])) == 0) {
                    is_root[i] = true;
                    root_count[i]++;
                }
            }
        }
    }

    // --- 3. Поиск самого длинного корневого слова ---
    int idx_longest = -1;
    int max_len = 0;

    for (int i = 0; i < count; i++) {
        if (is_root[i]) {
            int len = strlen(words[i]);
            if (len > max_len) {
                max_len = len;
                idx_longest = i;
            }
        }
    }

    // --- 4. Поиск самого важного корневого слова ---
    int idx_important = -1;
    int max_importance = 0;

    for (int i = 0; i < count; i++) {
        if (is_root[i]) {
            if (root_count[i] > max_importance) {
                max_importance = root_count[i];
                idx_important = i;
            }
        }
    }

    // --- 5. Запись результатов в файлы ---

    // Файл 1: Самое длинное корневое слово
    FILE* fout1 = nullptr;
    if (fopen_s(&fout1, "output_longest.txt", "w") == 0 && fout1) {  //  Исправлено
        if (idx_longest != -1) {
            fprintf(fout1, "Самое длинное корневое слово: %s\n", words[idx_longest]);
            fprintf(fout1, "Слова, для которых оно является корневым:\n");
            for (int j = 0; j < count; j++) {
                if (j != idx_longest && strncmp(words[idx_longest], words[j], strlen(words[idx_longest])) == 0) {
                    fprintf(fout1, "- %s\n", words[j]);
                }
            }
        }
        else {
            fprintf(fout1, "NO\n");
        }
        fclose(fout1);
        printf("Результат 1 записан в output_longest.txt\n");
    }

    // Файл 2: Самое важное корневое слово
    FILE* fout2 = nullptr;
    if (fopen_s(&fout2, "output_important.txt", "w") == 0 && fout2) {  //  Исправлено: fopen_s_s -> fopen_s
        if (idx_important != -1) {
            fprintf(fout2, "Самое важное слово: %s\n", words[idx_important]);
            fprintf(fout2, "Количество зависимых слов: %d\n", max_importance);
        }
        else {
            fprintf(fout2, "NO\n");
        }
        fclose(fout2);
        printf("Результат 2 записан в output_important.txt\n");
    }

    return 0;
}

