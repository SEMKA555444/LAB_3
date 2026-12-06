mod benchmarks;

use std::env;
use std::io::{self, Write};

fn read_line() -> Option<String> {
    let mut s = String::new();
    match io::stdin().read_line(&mut s) {
        Ok(0) | Err(_) => None,
        Ok(_) => Some(s.trim().to_string()),
    }
}

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() > 1 {
        match args[1].as_str() {
            "--help" | "-h" => {
                println!("Использование:");
                println!("  cargo run                    # Интерактивное меню");
                println!("  cargo test                   # Модульные тесты (Unit-Test Rust)");
                println!("  cargo run --release -- --bench # Бенчмарки производительности");
                return;
            }
            "--bench" | "-b" => {
                benchmarks::run_benchmarks();
                return;
            }
            _ => {}
        }
    }

    loop {
        println!("\n========================================");
        println!(" ЛР3. Задание 2: Benchmark (Rust)");
        println!("========================================");
        println!(" 1 - Запустить бенчмарки");
        println!(" 0 - Выход (для юнит-тестов: cargo test)");
        print!("Выберите режим: ");
        let _ = io::stdout().flush();

        let Some(choice) = read_line() else {
            break;
        };
        match choice.as_str() {
            "1" => benchmarks::run_benchmarks(),
            "0" => break,
            _ => println!("Неверный выбор."),
        }
    }
}
