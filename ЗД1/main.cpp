#include "database.hpp"
#include "interactive.hpp"
#include "tests.hpp"

#include <iostream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    string filename;
    string query;

    for (int i = 1; i < argc; ++i) {
        const string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            cout << "Использование:\n"
                 << "  " << argv[0] << "                                      # Интерактивное меню\n"
                 << "  " << argv[0] << " --test                               # Запуск встроенных проверок\n"
                 << "  " << argv[0] << " --interactive                        # Консольный режим СУБД\n"
                 << "  " << argv[0] << " --file <path> [--query '<cmd>']      # Выполнение запроса к файлу\n";
            return 0;
        }
        if (arg == "--test" || arg == "-t") {
            return runTests();
        }
        if (arg == "--interactive" || arg == "-i") {
            runInteractive();
            return 0;
        }
        if (arg == "--file" && i + 1 < argc) {
            filename = argv[++i];
        } else if (arg == "--query" && i + 1 < argc) {
            query = argv[++i];
        }
    }

    if (!filename.empty()) {
        Database db;
        db.loadFile(filename);
        if (!query.empty()) {
            bool modified = false;
            const bool ok = db.executeQuery(query, modified);
            if (modified) {
                db.saveFile(filename);
            }
            return ok ? 0 : 1;
        }
        runInteractive(filename);
        return 0;
    }

    runMenu();
    return 0;
}
