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
void SohranitRezultat(bool pobeda, const string& slovo, int oshibki, const string& igrok) {
    ofstream log("game_log.txt", ios::app);
    if (!log.is_open()) return;

    log << "Игрок: " << igrok
        << (pobeda ? " |ПОБЕДА" : " |ПОРАЖЕНИЕ")
        << " | Слово: " << slovo
        << " | Ошибок: " << oshibki << "/6\n";
    log.close();
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(time(0));

    vector<string> slova;
    string slovo;

    cout << "=== ИГРА ВИСЕЛИЦА ===\n";

    cout << "Введите Ваше Имя\n";
    string igrok;
    cin >> igrok;

    cout << "Выберите категорию:\n";
    cout << "1 - ЖИВОТНЫЕ (русские)\n";
    cout << "2 - ЖИВОТНЫЕ (английские)\n";
    cout << "3 - ФРУКТЫ (русские)\n";
    cout << "4 - ФРУКТЫ (английские)\n";
    cout << "5 - СТРАНЫ (русские)\n";
    cout << "6 - СТРАНЫ (английские)\n";
    cout << "Ваш выбор: ";
    int kat;
    cin >> kat;

    // Проверка что ввод корректный (число от 1 до 6)
    while (cin.fail() || kat < 1 || kat > 6) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Ошибка! Введите число от 1 до 6: ";
        cin >> kat;
    }
    string kat_name;
    bool isRussian = true;

    switch (kat) {
    case 1: kat_name = "ЖИВОТНЫЕ"; isRussian = true; break;
    case 2: kat_name = "ЖИВОТНЫЕ/ENG"; isRussian = false; break;
    case 3: kat_name = "ФРУКТЫ"; isRussian = true; break;
    case 4: kat_name = "ФРУКТЫ/ENG"; isRussian = false; break;
    case 5: kat_name = "СТРАНЫ"; isRussian = true; break;
    case 6: kat_name = "СТРАНЫ/ENG"; isRussian = false; break;
    default: kat_name = "ЖИВОТНЫЕ"; isRussian = true; break;
    }

    slova = ZagruzitSlovar("dictionary.txt", kat_name);

    if (slova.empty()) {
        if (isRussian) {
            string zapas[] = { "МЕДВЕДЬ", "ВОЛК", "ЛИСА", "ЗАЯЦ", "ТИГР", // Если ни одного слова не удалось загрузить, используем резервные слова
                               "ЛЕВ", "СЛОН", "ЖИРАФ", "ЗЕБРА", "КРОКОДИЛ" };
            for (int i = 0; i < 10; i++) slova.push_back(zapas[i]);
        }
        else {
            string zapas[] = { "BEAR", "WOLF", "FOX", "HARE", "TIGER",
                               "LION", "ELEPHANT", "GIRAFFE", "ZEBRA", "CROCODILE" };
            for (int i = 0; i < 10; i++) slova.push_back(zapas[i]);
        }
    }

    slovo = slova[rand() % slova.size()];

    if (!isRussian) {
        for (char& c : slovo) c = ENGNizToVerh(c);
    }

    string Skrytoe(slovo.length(), '_');
    string Neprav = "";
    int Oshibka = 0;

    while (Oshibka < 6 && Skrytoe != slovo) {
        Ochistka();

        cout << "                       === ИГРА ВИСЕЛИЦА ===\n";
        if (isRussian) cout << "|РУССКИЕ СЛОВА|\n\n";
        else cout << "|АНГЛИЙСКИЕ СЛОВА|\n\n";
        cout << "  _______\n";
        cout << "  |     |\n";
        if (Oshibka >= 1) cout << "  |     O\n";
        else cout << "  |\n";
        if (Oshibka >= 2) cout << "  |     |\n";
        else cout << "  |\n";
        if (Oshibka >= 3) cout << "  |    /";
        else cout << "  |";
        if (Oshibka >= 4) cout << "|";
        if (Oshibka >= 5) cout << "\\";
        cout << "\n";
        if (Oshibka >= 6) cout << "  |    / \\\n";

        cout << "\nСлово: ";
        for (int i = 0; i < Skrytoe.length(); i++) {
            cout << Skrytoe[i] << " ";
        }

        cout << "\nОшибки: ";
        for (int i = 0; i < Neprav.length(); i++) {
            cout << Neprav[i] << " ";
        }

        cout << "\nОсталось попыток: " << 6 - Oshibka;
        cout << "\n\nВведите букву: ";

        char Bukva;
        cin >> Bukva;
        //Проверка нужного языка
        if (isRussian) {
            Bukva = NizToVerh(Bukva);
            if ((Bukva >= 'A' && Bukva <= 'Z') || (Bukva >= 'a' && Bukva <= 'z')) {
                cout << "Переключите язык ввода на РУССКИЙ" << endl;
                Sleep(2000);
                continue;
            }
        }
        else {
            Bukva = ENGNizToVerh(Bukva);
            if ((Bukva >= 'А' && Bukva <= 'Я') || (Bukva >= 'а' && Bukva <= 'я')) {
                cout << "Переключите язык ввода на АНГЛИЙСКИЙ" << endl;
                Sleep(2000);
                continue;
            }
        }

        bool Povtor = false;  //Проверки повторного ввода буквы
        for (int i = 0; i < Skrytoe.length(); i++) {
            if (Skrytoe[i] == Bukva) Povtor = true;
        }
        for (int i = 0; i < Neprav.length(); i++) {
            if (Neprav[i] == Bukva) Povtor = true;
        }

        if (Povtor) {
            cout << "Такая буква уже вводилась!" << endl;
            Sleep(2000);
            continue;
        }

        bool Naiden = false; //Проверка найдена ли буква в слове
        for (int i = 0; i < slovo.length(); i++) {
            if (slovo[i] == Bukva) {
                Skrytoe[i] = Bukva;
                Naiden = true;
            }
        }

        if (!Naiden) {
            Neprav = Neprav + Bukva;
            Oshibka++;
        }
    }

    Ochistka();

    cout << "                       === ИГРА ВИСЕЛИЦА ===\n";
    if (isRussian) cout << "|РУССКИЕ СЛОВА|\n\n";
    else cout << "|АНГЛИЙСКИЕ СЛОВА|\n\n";
    cout << "  _______\n";
    cout << "  |     |\n";
    if (Oshibka >= 1) cout << "  |     O\n";
    else cout << "  |\n";
    if (Oshibka >= 2) cout << "  |     |\n";
    else cout << "  |\n";
    if (Oshibka >= 3) cout << "  |    /";
    else cout << "  |";
    if (Oshibka >= 4) cout << "|";
    if (Oshibka >= 5) cout << "\\";
    cout << "\n";
    if (Oshibka >= 6) cout << "  |    / \\\n";

    cout << "\nСлово: ";
    for (int i = 0; i < Skrytoe.length(); i++) {
        cout << Skrytoe[i] << " ";
    }

    cout << "\nОшибки: ";
    for (int i = 0; i < Neprav.length(); i++) {
        cout << Neprav[i] << " ";
    }

    cout << "\n\n";

    if (Skrytoe == slovo) {
        cout << igrok << " ПОЗДРАВЛЯЮ! Вы угадали слово: " << slovo << "\n";
    }
    else {
        cout << igrok << " ВЫ ПРОИГРАЛИ! Было загадано слово: " << slovo << "\n";
    }
    cout << "\n";

    SohranitRezultat(Skrytoe == slovo, slovo, Oshibka, igrok);
    cout << "Хотите сыграть ещё раз? " << "\n";
    cout << "Введите 1 если ДА, любой символ если НЕТ" << "\n";
    int Vybor = 0;
    cin >> Vybor;
    if (Vybor == 1) {
        return main();
    }
    else {
        cout << "~~~~~~~~~~~~~~~~~~~СПАСИБО ЗА ИГРУ!~~~~~~~~~~~~~~~~~~~" << "\n";
        string ex = "";
        for (int k = 0; k < 54; k++) {
            cout << ex << "-";
            Sleep(40);
        }
        return 0;
    }
}