mod interactive;
mod tests;

use std::env;
use task3_rust::database::Database;
use task3_rust::serialization::{BinarySerializer, TextSerializer};

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() > 1 {
        match args[1].as_str() {
            "--help" | "-h" => {
                println!("Использование:");
                println!("  {}               # Интерактивное меню", args[0]);
                println!(
                    "  {} --test        # Тесты бинарной и текстовой сериализации",
                    args[0]
                );
                println!("  {} --interactive # Консольный режим", args[0]);
                println!(
                    "  {} --demo        # Демо создания demo_rust.bin и demo_rust.txt",
                    args[0]
                );
                return;
            }
            "--test" | "-t" => {
                tests::run_tests();
                return;
            }
            "--interactive" | "-i" => {
                interactive::run_interactive();
                return;
            }
            "--demo" => {
                let mut db = Database::new();
                let mut m = false;
                db.execute_query("MPUSH_BACK arr 10", &mut m);
                db.execute_query("MPUSH_BACK arr hello", &mut m);
                db.execute_query("HSET dict lang rust", &mut m);
                db.execute_query("TINSERT tree 10", &mut m);
                db.execute_query("TINSERT tree 20", &mut m);
                let _ = BinarySerializer::save_database(&db, "demo_rust.bin");
                let _ = TextSerializer::save_database(&db, "demo_rust.txt");
                println!("Сохранено demo_rust.bin и demo_rust.txt.");
                return;
            }
            _ => {}
        }
    }

    interactive::run_menu();
}
