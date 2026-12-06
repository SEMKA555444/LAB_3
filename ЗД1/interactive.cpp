#include "interactive.hpp"
#include "database.hpp"
#include "tests.hpp"
#include "value.hpp"

#include <iostream>
#include <string>

using namespace std;

void runInteractive(const string& filename) {
    Database db;
    db.loadFile(filename);

    cout << "\n--- Интерактивный режим СУБД АСД (Задание 1, ООП C++) ---\n";
    cout << "Файл данных: " << filename << '\n';
    cout << "Примеры команд: MPUSH_BACK a 10, FPUSH_BACK f x, LPUSH_BACK l y,\n";
    cout << "  SPUSH s 42, QPUSH q 7, HSET h key val, TINSERT t 15, PRINT a\n";
    cout << "Введите EXIT или QUIT для выхода.\n";

    string line;
    while (true) {
        cout << "dbms> ";
        if (!getline(cin, line)) {
            break;
        }
        const size_t first = line.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            continue;
        }
        const size_t last = line.find_last_not_of(" \t\r\n");
        const string trimmed = line.substr(first, last - first + 1);
        const string upper = Value::toUpper(trimmed);
        if (upper == "EXIT" || upper == "QUIT") {
            break;
        }

        bool modified = false;
        db.executeQuery(trimmed, modified);
        if (modified) {
            db.saveFile(filename);
        }
    }
}

void runMenu(const string& filename) {
    while (true) {
        cout << "\n========================================\n";
        cout << " ЛР3. Задание 1: Классы АСД (ООП, C++)\n";
        cout << "========================================\n";
        cout << " 1 - Запустить демонстрационные тесты\n";
        cout << " 2 - Интерактивный режим команд СУБД\n";
        cout << " 0 - Выход\n";
        cout << "Выберите режим: ";

        string choice;
        if (!getline(cin, choice)) {
            break;
        }
        if (choice == "1") {
            runTests();
        } else if (choice == "2") {
            runInteractive(filename);
        } else if (choice == "0") {
            break;
        } else {
            cout << "Неверный выбор.\n";
        }
    }
}
