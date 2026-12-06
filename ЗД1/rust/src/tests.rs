use task1_rust::array::Array;
use task1_rust::complete_binary_tree::CompleteBinaryTree;
use task1_rust::database::Database;
use task1_rust::doubly_linked_list::DoublyLinkedList;
use task1_rust::hash_table::{CollisionMode, HashTable};
use task1_rust::one_linked_list::OneLinkedList;
use task1_rust::queue::Queue;
use task1_rust::stack::Stack;
use task1_rust::value::Value;

pub fn run_tests() {
    println!("============================================================");
    println!(" Лабораторная работа 3. Задание 1 (Классы АСД - Rust)");
    println!(" Вариант 15 (Дерево: CompleteBinaryTree)");
    println!("============================================================");

    let mut arr = Array::new();
    arr.push_back(10);
    arr.push_back(30);
    assert!(arr.insert(1, 20).is_ok());
    assert_eq!(arr.len(), 3);
    assert_eq!(arr.get(1), Some(&20));
    assert!(arr.set(2, 42).is_ok());
    assert!(arr.erase(0).is_ok());
    assert_eq!(arr.as_slice(), &[20, 42]);
    println!("[OK] Array<T> (Rust, инкапсуляция полей, базовые операции)");

    let mut slist = OneLinkedList::new();
    slist.push_back("b");
    slist.push_front("a");
    assert!(slist.insert_after(&"b", "c"));
    assert!(slist.insert_before(&"b", "ab"));
    assert_eq!(slist.len(), 4);
    assert_eq!(slist.search_by_value(&"ab"), Some(1));
    assert!(slist.remove_before(&"b"));
    assert!(slist.remove_after(&"b"));
    assert_eq!(slist.len(), 2);
    println!("[OK] OneLinkedList<T>");

    let mut dlist = DoublyLinkedList::new();
    dlist.push_back(10);
    dlist.push_front(5);
    assert!(dlist.insert_before(&10, 7));
    assert!(dlist.insert_after(&10, 15));
    assert_eq!(dlist.remove_by_value(&7), 1);
    assert_eq!(dlist.pop_front(), Some(5));
    assert_eq!(dlist.pop_back(), Some(15));
    assert_eq!(dlist.len(), 1);
    println!("[OK] DoublyLinkedList<T>");

    let mut st = Stack::new();
    st.push(1);
    st.push(2);
    assert_eq!(st.top(), Some(&2));
    assert_eq!(st.pop(), Some(2));

    let mut q = Queue::new();
    q.push("first");
    q.push("second");
    assert_eq!(q.front(), Some(&"first"));
    assert_eq!(q.pop(), Some("first"));
    println!("[OK] Stack<T> и Queue<T>");

    let mut ht = HashTable::new(7, CollisionMode::DoubleHashing);
    for i in 0..20 {
        assert!(ht.insert(format!("key_{i}"), i * 10));
    }
    assert_eq!(ht.size(), 20);
    assert_eq!(ht.get("key_15"), Some(&150));
    assert!(ht.remove("key_15"));
    assert!(!ht.contains("key_15"));
    println!("[OK] HashTable<K, V> (DoubleHashing, Auto-Rehash, Delete)");

    let mut tree = CompleteBinaryTree::new();
    tree.insert(10.0);
    tree.insert(20.0);
    tree.insert(30.0);
    tree.insert(40.0);
    assert_eq!(tree.size(), 4);
    assert!(tree.is_complete());
    assert!(tree.search(30.0));
    assert!(tree.find_successor(20.0).is_some());
    assert!(tree.remove(20.0));
    assert!(!tree.search(20.0) && tree.is_complete());
    println!("[OK] CompleteBinaryTree (Вариант 15)");

    let tmp_file = "zd1_rust_test_tmp.data";
    let mut db = Database::new();
    let mut modified = false;
    assert!(db.execute_query("MPUSH_BACK myarr 10", &mut modified));
    assert!(db.execute_query("HSET myhash lang rust", &mut modified));
    assert!(db.execute_query("TINSERT mytree 42", &mut modified));
    assert!(db.save_file(tmp_file).is_ok());

    let mut reloaded = Database::new();
    assert!(reloaded.load_file(tmp_file).is_ok());
    assert_eq!(reloaded.arrays().get("myarr").map(Array::len), Some(1));
    assert_eq!(
        reloaded
            .hash_tables()
            .get("myhash")
            .and_then(|h| h.get("lang")),
        Some(&Value::Text("rust".to_string()))
    );
    assert!(reloaded
        .trees()
        .get("mytree")
        .is_some_and(|t| t.search(42.0)));
    let _ = std::fs::remove_file(tmp_file);
    println!("[OK] Database (многоструктурная БД и файловое сохранение)");

    println!("Все проверки ЗД1 (Rust) успешно пройдены!");
}
