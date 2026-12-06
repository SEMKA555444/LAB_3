#include "interactive.hpp"
#include "serializer.hpp"
#include "tests.hpp"
#include "value.hpp"

#include <iostream>
#include <string>

using namespace std;

void runInteractive() {
    Database db;
    cout << "\n--- Интерактивный режим сериализации (Задание 3, C++) ---\n";
    cout << "Команды АСД: MPUSH_BACK/FPUSH_BACK/LPUSH_BACK/SPUSH/QPUSH/HSET/TINSERT/PRINT\n";
    cout << "Команды сериализации:\n";
    cout << "  SAVE_BIN <file>   | LOAD_BIN <file>\n";
    cout << "  SAVE_TXT <file>   | LOAD_TXT <file>\n";
    cout << "  EXIT / QUIT\n";

    string line;
    while (true) {
        cout << "ser> ";
        if (!getline(cin, line)) {
            break;
        }
        const vector<string> tokens = Value::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        const string cmd = Value::toUpper(tokens[0]);
        if (cmd == "EXIT" || cmd == "QUIT") {
            break;
        }
        if (cmd == "SAVE_BIN" && tokens.size() >= 2) {
            cout << (BinarySerializer::saveDatabase(db, tokens[1]) ? "-> Сохранено (BIN)\n" : "-> Ошибка записи\n");
        } else if (cmd == "LOAD_BIN" && tokens.size() >= 2) {
            cout << (BinarySerializer::loadDatabase(db, tokens[1]) ? "-> Загружено (BIN)\n" : "-> Ошибка чтения\n");
        } else if (cmd == "SAVE_TXT" && tokens.size() >= 2) {
            cout << (TextSerializer::saveDatabase(db, tokens[1]) ? "-> Сохранено (TXT)\n" : "-> Ошибка записи\n");
        } else if (cmd == "LOAD_TXT" && tokens.size() >= 2) {
            cout << (TextSerializer::loadDatabase(db, tokens[1]) ? "-> Загружено (TXT)\n" : "-> Ошибка чтения\n");
        } else {
            bool mod = false;
            db.executeQuery(line, mod);
        }
    }
}

void runMenu() {
    while (true) {
        cout << "\n=============================================\n";
        cout << " ЛР3. Задание 3: Сериализация (BIN/TXT, C++)\n";
        cout << "=============================================\n";
        cout << " 1 - Запустить тесты сериализации\n";
        cout << " 2 - Интерактивная консоль (БД + BIN/TXT)\n";
        cout << " 0 - Выход\n";
        cout << "Выберите режим: ";

        string choice;
        if (!getline(cin, choice)) {
            break;
        }
        if (choice == "1") {
            runTests();
        } else if (choice == "2") {
            runInteractive();
        } else if (choice == "0") {
            break;
        } else {
            cout << "Неверный выбор.\n";
        }
    }
}
