use std::io::Cursor;

use task3_rust::array::Array;
use task3_rust::complete_binary_tree::CompleteBinaryTree;
use task3_rust::database::Database;
use task3_rust::hash_table::CollisionMode;
use task3_rust::serialization::{BinarySerializer, TextSerializer};
use task3_rust::value::Value;

pub fn build_sample_db() -> Database {
    let mut db = Database::new();
    let mut modified = false;

    db.execute_query("MPUSH_BACK arr 10", &mut modified);
    db.execute_query("MPUSH_BACK arr 3.14159", &mut modified);
    db.execute_query("MPUSH_BACK arr 'hello world'", &mut modified);
    db.arrays_mut()
        .entry("arr".to_string())
        .or_default()
        .push_back(Value::Text("42".to_string()));
    db.arrays_mut()
        .entry("arr".to_string())
        .or_default()
        .push_back(Value::Text("line1\nline2\t\"quoted\"".to_string()));

    db.execute_query("FPUSH_BACK slist alpha", &mut modified);
    db.execute_query("FPUSH_BACK slist 100", &mut modified);

    db.execute_query("LPUSH_BACK dlist 1", &mut modified);
    db.execute_query("LPUSH_BACK dlist two", &mut modified);

    db.execute_query("SPUSH st bottom", &mut modified);
    db.execute_query("SPUSH st top", &mut modified);

    db.execute_query("QPUSH q first", &mut modified);
    db.execute_query("QPUSH q second", &mut modified);

    let ht = db
        .hash_tables_mut()
        .entry("ht".to_string())
        .or_insert_with(|| {
            task3_rust::hash_table::HashTable::new(17, CollisionMode::LinearProbing)
        });
    ht.insert("k 1".to_string(), Value::Number(777.0));
    ht.insert("empty_str".to_string(), Value::Text(String::new()));

    db.execute_query("TINSERT tree 10", &mut modified);
    db.execute_query("TINSERT tree 20", &mut modified);
    db.execute_query("TINSERT tree 30", &mut modified);
    db.execute_query("TINSERT tree 40", &mut modified);
    db
}

pub fn assert_databases_equal(a: &Database, b: &Database) {
    assert_eq!(
        a.arrays().get("arr").map(Array::to_vec),
        b.arrays().get("arr").map(Array::to_vec)
    );
    let arr_b = b.arrays().get("arr").expect("arr exists");
    assert_eq!(arr_b.get(3), Some(&Value::Text("42".to_string())));
    assert_eq!(
        arr_b.get(4),
        Some(&Value::Text("line1\nline2\t\"quoted\"".to_string()))
    );

    assert_eq!(
        a.single_lists().get("slist").map(|l| l.to_vec()),
        b.single_lists().get("slist").map(|l| l.to_vec())
    );
    assert_eq!(
        a.double_lists().get("dlist").map(|l| l.to_vec()),
        b.double_lists().get("dlist").map(|l| l.to_vec())
    );
    assert_eq!(
        a.stacks().get("st").map(|s| s.to_vec_bottom_to_top()),
        b.stacks().get("st").map(|s| s.to_vec_bottom_to_top())
    );
    assert_eq!(
        a.queues().get("q").map(|q| q.to_vec()),
        b.queues().get("q").map(|q| q.to_vec())
    );

    let hta = a.hash_tables().get("ht").expect("ht in a");
    let htb = b.hash_tables().get("ht").expect("ht in b");
    assert_eq!(hta.size(), htb.size());
    assert_eq!(hta.collision_mode(), htb.collision_mode());
    assert_eq!(htb.get("k 1"), Some(&Value::Number(777.0)));
    assert_eq!(htb.get("empty_str"), Some(&Value::Text(String::new())));

    let ta = a.trees().get("tree").expect("tree in a");
    let tb = b.trees().get("tree").expect("tree in b");
    assert_eq!(ta.to_bfs_vec(), tb.to_bfs_vec());
    assert!(tb.is_complete());
}

pub fn run_tests() {
    println!("============================================================");
    println!(" ЛР3. Задание 3: Сериализация и десериализация (Rust)");
    println!(" Форматы: Бинарный (LR3B) и Текстовый (LR3_TEXT v1)");
    println!("============================================================");

    let original = build_sample_db();

    let bin_path = "zd3_test_rust.bin";
    assert!(BinarySerializer::save_database(&original, bin_path).is_ok());
    let mut from_bin = Database::new();
    assert!(BinarySerializer::load_database(&mut from_bin, bin_path).is_ok());
    assert_databases_equal(&original, &from_bin);
    let _ = std::fs::remove_file(bin_path);
    println!("[OK] Бинарная сериализация/десериализация Database (LR3B)");

    let txt_path = "zd3_test_rust.txt";
    assert!(TextSerializer::save_database(&original, txt_path).is_ok());
    let mut from_txt = Database::new();
    assert!(TextSerializer::load_database(&mut from_txt, txt_path).is_ok());
    assert_databases_equal(&original, &from_txt);
    let _ = std::fs::remove_file(txt_path);
    println!("[OK] Текстовая сериализация/десериализация Database (LR3_TEXT v1)");

    let mut buf = Vec::new();
    let mut arr = Array::new();
    arr.push_back(Value::Number(1.5));
    arr.push_back(Value::Text("text".to_string()));
    assert!(BinarySerializer::serialize_array(&mut buf, &arr).is_ok());
    let mut cursor = Cursor::new(buf);
    let arr2 = BinarySerializer::deserialize_array(&mut cursor).expect("deserialize array");
    assert_eq!(arr.to_vec(), arr2.to_vec());

    let mut tbuf = Vec::new();
    let mut tree = CompleteBinaryTree::new();
    tree.insert(5.0);
    tree.insert(10.0);
    tree.insert(15.0);
    assert!(BinarySerializer::serialize_tree(&mut tbuf, &tree).is_ok());
    let mut tcursor = Cursor::new(tbuf);
    let tree2 = BinarySerializer::deserialize_tree(&mut tcursor).expect("deserialize tree");
    assert_eq!(tree.to_bfs_vec(), tree2.to_bfs_vec());
    println!("[OK] Потоковая сериализация отдельных структур");

    println!("Все тесты ЗД3 (Rust) успешно пройдены!");
}
