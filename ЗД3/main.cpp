#include "interactive.hpp"
#include "serializer.hpp"
#include "tests.hpp"

#include <iostream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc > 1) {
        const string arg = argv[1];
        if (arg == "--help" || arg == "-h") {
            cout << "Использование:\n"
                 << "  " << argv[0] << "              # Интерактивное меню\n"
                 << "  " << argv[0] << " --test       # Тесты бинарной и текстовой сериализации\n"
                 << "  " << argv[0] << " --interactive# Консольный режим\n"
                 << "  " << argv[0] << " --demo       # Демо: создать БД, сохранить в .bin и .txt, загрузить обратно\n";
            return 0;
        }
        if (arg == "--test" || arg == "-t") {
            return runTests();
        }
        if (arg == "--interactive" || arg == "-i") {
            runInteractive();
            return 0;
        }
        if (arg == "--demo") {
            Database db;
            bool mod = false;
            db.executeQuery("MPUSH_BACK arr 10", mod);
            db.executeQuery("MPUSH_BACK arr hello", mod);
            db.executeQuery("HSET dict lang cpp", mod);
            db.executeQuery("TINSERT tree 10", mod);
            db.executeQuery("TINSERT tree 20", mod);
            BinarySerializer::saveDatabase(db, "demo_cpp.bin");
            TextSerializer::saveDatabase(db, "demo_cpp.txt");
            Database loadedBin;
            Database loadedTxt;
            BinarySerializer::loadDatabase(loadedBin, "demo_cpp.bin");
            TextSerializer::loadDatabase(loadedTxt, "demo_cpp.txt");
            cout << "Сохранено demo_cpp.bin и demo_cpp.txt и успешно десериализовано.\n";
            return 0;
        }
    }

    runMenu();
    return 0;
}
