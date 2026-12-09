#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>      // Базовий ввід/вивід (printf, puts, fgets)
#include <string.h>     // Робота з рядками (strcmp, strcat, strcspn)
#include <windows.h>    // Налаштування кодування консолі Windows (SetConsoleCP)



const int MAX_LEN = 256;    // Максимальна довжина вхідного та вихідного рядків
const int MAX_WORDS = 100;  // Максимальна кількість слів у рядку
const int MAX_WORD = 50;    // Максимальна довжина одного слова (разом із '\0')


char str[MAX_LEN];                  // Початковий рядок, введений користувачем
char words[MAX_WORDS][MAX_WORD];    // Двовимірний масив виділених слів
int wordCount = 0;                  // Фактична кількість слів у масиві words
bool duplicate[MAX_WORDS];          // Прапорці: true — слово є дублікатом і буде пропущене
int repeatedCount = 0;              // Кількість унікальних слів, які зустрічаються >= 2 разів
int removedCount = 0;               // Загальна кількість видалених повторних входжень
char result[MAX_LEN];               // Підсумковий рядок без дублікатів

//================== розбиття рядка на слова ==================//
// Розбиває рядок s на окремі слова, розділені пробілами (ігнорує зайві пробіли)
void splitWords(char s[]) {
    int i = 0, j = 0;
    wordCount = 0;

    while (s[i] != '\0' && wordCount < MAX_WORDS) {
        // Пропускаємо пробіли на початку або між словами
        while (s[i] == ' ') {
            i++;
        }
        if (s[i] == '\0') { // Якщо дійшли до кінця рядка — виходимо
            break;
        }

        // Копіюємо символи поточного слова в масив words[wordCount]
        j = 0;
        while (s[i] != '\0' && s[i] != ' ' && j < MAX_WORD - 1) {
            words[wordCount][j++] = s[i++];
        }
        words[wordCount][j] = '\0'; // Завершуємо слово нуль-символом
        wordCount++;                // Збільшуємо лічильник слів
    }
}

//================== пошук дублікатів слів ==================//
void findDuplicates() {
    int a, b;
    bool hasDuplicate;

    repeatedCount = 0;
    removedCount = 0;

    // Початково жодне слово не позначене як дублікат
    for (a = 0; a < wordCount; a++) {
        duplicate[a] = false;
    }

    // Зовнішній цикл бере слово words[a] як потенційний оригінал
    for (a = 0; a < wordCount; a++) {
        if (duplicate[a]) { // Якщо це слово вже було визнане дублікатом — пропускаємо
            continue;
        }

        hasDuplicate = false;

        // Внутрішній цикл шукає такі самі слова правіше від позиції a
        for (b = a + 1; b < wordCount; b++) {
            if (!duplicate[b] && strcmp(words[a], words[b]) == 0) {
                duplicate[b] = true; // Позначаємо повторне слово для видалення
                hasDuplicate = true; // Фіксуємо, що слово words[a] повторюється
                removedCount++;      // Збільшуємо лічильник видалених дублікатів
            }
        }

        // Якщо знайдено хоча б один повтор слова words[a]
        if (hasDuplicate) {
            repeatedCount++;
            printf("Слово \"%s\" повторюється\n", words[a]);
        }
    }

    printf("Кількість слів, що повторюються: %d\n", repeatedCount);
    printf("Кількість видалених дублікатів: %d\n", removedCount);
}

//================== формування рядка без дублікатів ==================//
// Склеює в result усі слова, які не позначені як duplicate[a] == true
void buildResult() {
    int a;
    int first = 1; // Прапорець першого слова (щоб не ставити пробіл перед ним)

	result[0] = '\0'; // Робимо result порожнім рядком перед об'єднанням

    for (a = 0; a < wordCount; a++) {
        if (duplicate[a]) { // Пропускаємо дублікати
            continue;
        }

        if (!first) {
            strcat(result, " "); // Додаємо роздільник між словами
        }
        strcat(result, words[a]); // Дописуємо чергове унікальне слово
        first = 0;
    }

    puts("Рядок без дублікатів:");
    puts(result);
}

//================== головна програма ==================//
int main() {
    // Встановлюємо кодову сторінку Windows-1251 для коректної кирилиці в консолі
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    puts("Введіть рядок слів (слова розділяються пробілами):");
    fgets(str, MAX_LEN, stdin);      // Зчитуємо рядок разом із пробілами
    str[strcspn(str, "\n")] = '\0';  // Видаляємо символ переносу рядка '\n', якщо він є

    splitWords(str);   // 1. Розбиваємо введений рядок на слова
    findDuplicates();  // 2. Знаходимо повторення та рахуємо дублікати
    buildResult();     // 3. Формуємо та виводимо рядок без дублікатів
}