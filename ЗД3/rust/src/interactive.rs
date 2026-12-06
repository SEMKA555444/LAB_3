use std::io::{self, Write};

use crate::tests::run_tests;
use task3_rust::database::Database;
use task3_rust::serialization::{BinarySerializer, TextSerializer};
use task3_rust::value::tokenize;

fn read_line() -> Option<String> {
    let mut s = String::new();
    match io::stdin().read_line(&mut s) {
        Ok(0) | Err(_) => None,
        Ok(_) => Some(s.trim().to_string()),
    }
}

pub fn run_interactive() {
    let mut db = Database::new();
    println!("\n--- Интерактивный режим сериализации (Задание 3, Rust) ---");
    println!("Команды АСД: MPUSH_BACK/FPUSH_BACK/LPUSH_BACK/SPUSH/QPUSH/HSET/TINSERT/PRINT");
    println!("Команды сериализации: SAVE_BIN <file>, LOAD_BIN <file>, SAVE_TXT <file>, LOAD_TXT <file>, EXIT");

    loop {
        print!("ser> ");
        let _ = io::stdout().flush();
        let Some(line) = read_line() else {
            break;
        };
        let tokens = tokenize(&line);
        if tokens.is_empty() {
            continue;
        }
        let cmd = tokens[0].to_uppercase();
        if cmd == "EXIT" || cmd == "QUIT" {
            break;
        }
        if cmd == "SAVE_BIN" && tokens.len() >= 2 {
            match BinarySerializer::save_database(&db, &tokens[1]) {
                Ok(()) => println!("-> Сохранено (BIN)"),
                Err(e) => println!("-> Ошибка: {e}"),
            }
        } else if cmd == "LOAD_BIN" && tokens.len() >= 2 {
            match BinarySerializer::load_database(&mut db, &tokens[1]) {
                Ok(()) => println!("-> Загружено (BIN)"),
                Err(e) => println!("-> Ошибка: {e}"),
            }
        } else if cmd == "SAVE_TXT" && tokens.len() >= 2 {
            match TextSerializer::save_database(&db, &tokens[1]) {
                Ok(()) => println!("-> Сохранено (TXT)"),
                Err(e) => println!("-> Ошибка: {e}"),
            }
        } else if cmd == "LOAD_TXT" && tokens.len() >= 2 {
            match TextSerializer::load_database(&mut db, &tokens[1]) {
                Ok(()) => println!("-> Загружено (TXT)"),
                Err(e) => println!("-> Ошибка: {e}"),
            }
        } else {
            let mut modified = false;
            db.execute_query(&line, &mut modified);
        }
    }
}

pub fn run_menu() {
    loop {
        println!("\n==============================================");
        println!(" ЛР3. Задание 3: Сериализация (BIN/TXT, Rust)");
        println!("==============================================");
        println!(" 1 - Запустить тесты сериализации");
        println!(" 2 - Интерактивная консоль (БД + BIN/TXT)");
        println!(" 0 - Выход");
        print!("Выберите режим: ");
        let _ = io::stdout().flush();

        let Some(choice) = read_line() else {
            break;
        };
        match choice.as_str() {
            "1" => run_tests(),
            "2" => run_interactive(),
            "0" => break,
            _ => println!("Неверный выбор."),
        }
    }
}
