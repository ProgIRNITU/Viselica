#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <windows.h>
#include <fstream>
#include <vector>

using namespace std;

// Функция для перевода русской буквы в верхний регистр
char NizToVerh(char c) {
    string  niz = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    string verh = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";

    for (int i = 0; i < niz.length(); i++) {
        if (c == niz[i]) {
            return verh[i];
        }
    }
    return c;
}

// Функция для перевода английской буквы в верхний регистр
char ENGNizToVerh(char c) {
    string  niz = "abcdefghijklmnopqrstuvwxyz";
    string verh = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

    for (int i = 0; i < niz.length(); i++) {
        if (c == niz[i]) {
            return verh[i];
        }
    }
    return c;
}

// Функция очистки консоли
void Ochistka() {
    system("cls");
}

// Загружает слова из файла по указанной категории
vector<string> ZagruzitSlovar(const string& filename, const string& category) {
    vector<string> slova;
    ifstream file(filename);
    if (!file.is_open()) return slova;

    string line;
    bool Tekyshaya = false;

    while (getline(file, line)) {
        if (line.empty()) continue;

        if (line[0] == '[' && line[line.length() - 1] == ']') { //Проверка наличия категории
            string cat = line.substr(1, line.length() - 2);
            Tekyshaya = (cat == category);
        }
        else if (Tekyshaya) {
            if (category.find("/ENG") != string::npos) {
                for (char& c : line) c = ENGNizToVerh(c);
            }
            else {
                for (char& c : line) c = NizToVerh(c);
            }
            slova.push_back(line);
        }
    }
    return slova;
}

// Сохраняет результат игры в файл game_log.txt
void SohranitRezultat(bool pobeda, const string& slovo, int oshibki) {
    ofstream log("game_log.txt", ios::app);
    if (!log.is_open()) return;

    log << (pobeda ? "ПОБЕДА" : "ПОРАЖЕНИЕ")
        << " | Слово: " << slovo
        << " | Ошибок: " << oshibki << "/6\n";
    log.close();
}