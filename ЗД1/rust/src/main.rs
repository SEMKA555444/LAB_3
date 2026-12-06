mod interactive;
mod tests;

use std::env;
use std::process;

use task1_rust::database::Database;

fn main() {
    let args: Vec<String> = env::args().collect();
    let mut filename = String::new();
    let mut query = String::new();

    let mut i = 1;
    while i < args.len() {
        match args[i].as_str() {
            "--help" | "-h" => {
                println!("Использование:");
                println!(
                    "  {}                                 # Интерактивное меню",
                    args[0]
                );
                println!(
                    "  {} --test                          # Встроенные проверки",
                    args[0]
                );
                println!(
                    "  {} --interactive                   # Консольный режим СУБД",
                    args[0]
                );
                println!(
                    "  {} --file <path> [--query '<cmd>'] # Запрос к файлу",
                    args[0]
                );
                return;
            }
            "--test" | "-t" => {
                tests::run_tests();
                return;
            }
            "--interactive" | "-i" => {
                interactive::run_interactive("db_zd1_rust.data");
                return;
            }
            "--file" if i + 1 < args.len() => {
                filename = args[i + 1].clone();
                i += 1;
            }
            "--query" if i + 1 < args.len() => {
                query = args[i + 1].clone();
                i += 1;
            }
            _ => {}
        }
        i += 1;
    }

    if !filename.is_empty() {
        let mut db = Database::new();
        let _ = db.load_file(&filename);
        if !query.is_empty() {
            let mut modified = false;
            let ok = db.execute_query(&query, &mut modified);
            if modified {
                let _ = db.save_file(&filename);
            }
            if !ok {
                process::exit(1);
            }
            return;
        }
        interactive::run_interactive(&filename);
        return;
    }

    interactive::run_menu("db_zd1_rust.data");
}
