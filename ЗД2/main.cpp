#include "benchmarks.hpp"
#include "test_framework.hpp"

#include <iostream>
#include <string>

using namespace std;

static void runMenu() {
    while (true) {
        cout << "\n========================================\n";
        cout << " ЛР3. Задание 2: Тесты и Benchmark (C++)\n";
        cout << "========================================\n";
        cout << " 1 - Запустить юнит-тесты\n";
        cout << " 2 - Запустить бенчмарки\n";
        cout << " 3 - Запустить тесты и бенчмарки\n";
        cout << " 0 - Выход\n";
        cout << "Выберите режим: ";

        string choice;
        if (!getline(cin, choice)) {
            break;
        }
        if (choice == "1") {
            testfw::TestRegistry::instance().runAll();
        } else if (choice == "2") {
            runBenchmarks();
        } else if (choice == "3") {
            testfw::TestRegistry::instance().runAll();
            runBenchmarks();
        } else if (choice == "0") {
            break;
        } else {
            cout << "Неверный выбор.\n";
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        const string arg = argv[1];
        if (arg == "--help" || arg == "-h") {
            cout << "Использование:\n"
                 << "  " << argv[0] << "            # Интерактивное меню\n"
                 << "  " << argv[0] << " --test     # Запуск модульных тестов\n"
                 << "  " << argv[0] << " --bench    # Запуск бенчмарков\n"
                 << "  " << argv[0] << " --all      # Тесты + бенчмарки\n";
            return 0;
        }
        if (arg == "--test" || arg == "-t") {
            return testfw::TestRegistry::instance().runAll();
        }
        if (arg == "--bench" || arg == "-b") {
            runBenchmarks();
            return 0;
        }
        if (arg == "--all" || arg == "-a") {
            const int rc = testfw::TestRegistry::instance().runAll();
            runBenchmarks();
            return rc;
        }
    }

    runMenu();
    return 0;
}
