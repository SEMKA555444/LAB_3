use std::io::{self, Write};

use crate::tests::run_tests;
use task1_rust::database::Database;

fn read_line() -> Option<String> {
    let mut s = String::new();
    match io::stdin().read_line(&mut s) {
        Ok(0) | Err(_) => None,
        Ok(_) => Some(s.trim().to_string()),
    }
}

pub fn run_interactive(filename: &str) {
    let mut db = Database::new();
    let _ = db.load_file(filename);

    println!("\n--- Интерактивный режим СУБД АСД (Задание 1, ООП Rust) ---");
    println!("Файл данных: {filename}");
    println!("Примеры: MPUSH_BACK a 10, FPUSH_BACK f x, LPUSH_BACK l y,");
    println!("  SPUSH s 42, QPUSH q 7, HSET h key val, TINSERT t 15, PRINT a");
    println!("Введите EXIT или QUIT для выхода.");

    loop {
        print!("dbms> ");
        let _ = io::stdout().flush();
        let Some(line) = read_line() else {
            break;
        };
        if line.is_empty() {
            continue;
        }
        let upper = line.to_uppercase();
        if upper == "EXIT" || upper == "QUIT" {
            break;
        }
        let mut modified = false;
        db.execute_query(&line, &mut modified);
        if modified {
            let _ = db.save_file(filename);
        }
    }
}

pub fn run_menu(filename: &str) {
    loop {
        println!("\n========================================");
        println!(" ЛР3. Задание 1: Классы АСД (ООП, Rust)");
        println!("========================================");
        println!(" 1 - Запустить демонстрационные тесты");
        println!(" 2 - Интерактивный режим команд СУБД");
        println!(" 0 - Выход");
        print!("Выберите режим: ");
        let _ = io::stdout().flush();

        let Some(choice) = read_line() else {
            break;
        };
        match choice.as_str() {
            "1" => run_tests(),
            "2" => run_interactive(filename),
            "0" => break,
            _ => println!("Неверный выбор."),
        }
    }
}
