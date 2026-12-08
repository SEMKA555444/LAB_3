use crate::{
    CompleteBinaryTree, DoubleHashTable, DoubleList, ForwardList, LinearTable, MyArray, MyQueue,
    MyStack,
};
use std::fs::{remove_file, write};
use std::panic::{catch_unwind, AssertUnwindSafe};

pub fn test_array() -> bool {
    let mut arr = MyArray::new();
    if arr.length() != 0 || arr.get(0) != "ERROR: Index out of bounds" {
        return false;
    }
    arr.push_back(String::from("a"));
    arr.push_back(String::from("c"));
    arr.insert_at(1, String::from("b"));
    arr.set(2, String::from("c2"));
    arr.remove_at(0);
    if arr.length() != 2 || arr.get(0) != "b" || arr.get(1) != "c2" {
        return false;
    }
    let txt = "rust_test_arr.txt";
    let bin = "rust_test_arr.bin";
    let ok = arr.save_to_file(txt) && arr.save_binary(bin);
    let mut loaded_t = MyArray::new();
    let mut loaded_b = MyArray::new();
    let loaded = loaded_t.load_from_file(txt)
        && loaded_b.load_binary(bin)
        && loaded_t.get(1) == "c2"
        && loaded_b.get(0) == "b"
        && !loaded_t.load_from_file("no_arr.txt")
        && !loaded_b.load_binary("no_arr.bin");
    let _ = remove_file(txt);
    let _ = remove_file(bin);
    ok && loaded
}

pub fn test_forward_list() -> bool {
    let mut list = ForwardList::new();
    if list.get_first() != "EMPTY" || list.get_last() != "EMPTY" {
        return false;
    }
    list.push_back(String::from("b"));
    list.push_front(String::from("a"));
    list.insert_after("b", String::from("d"));
    list.insert_before("d", String::from("c"));
    list.remove_after("b");
    list.remove_before("d");
    list.remove("a");
    if list.get_first() != "d" || !list.find("d") {
        return false;
    }
    list.pop_back();
    list.push_back(String::from("x"));
    list.push_back(String::from("y"));
    let txt = "rust_test_fl.txt";
    let bin = "rust_test_fl.bin";
    list.save_to_file(txt);
    list.save_binary(bin);
    let mut lt = ForwardList::new();
    let mut lb = ForwardList::new();
    let ok = lt.load_from_file(txt)
        && lb.load_binary(bin)
        && lt.get_first() == "x"
        && lb.get_last() == "y";
    let _ = remove_file(txt);
    let _ = remove_file(bin);
    ok
}

pub fn test_double_list() -> bool {
    let mut list = DoubleList::new();
    list.push_back(String::from("b"));
    list.push_front(String::from("a"));
    list.insert_after("b", String::from("c"));
    list.insert_before("c", String::from("b2"));
    list.remove_before("c");
    list.remove_after("b");
    list.remove("a");
    if list.get_first() != "b" || list.get_last() != "b" {
        return false;
    }
    let txt = "rust_test_dl.txt";
    let bin = "rust_test_dl.bin";
    list.save_to_file(txt);
    list.save_binary(bin);
    let mut lt = DoubleList::new();
    let mut lb = DoubleList::new();
    let ok = lt.load_from_file(txt)
        && lb.load_binary(bin)
        && lt.get_first() == "b"
        && lb.get_last() == "b";
    let _ = remove_file(txt);
    let _ = remove_file(bin);
    ok
}

pub fn test_stack_queue() -> bool {
    let mut st = MyStack::new();
    if !st.empty() || st.pop() != "EMPTY" || st.peek() != "EMPTY" {
        return false;
    }
    st.push(String::from("s1"));
    st.push(String::from("s2"));
    if st.peek() != "s2" || st.pop() != "s2" || st.get_size() != 1 {
        return false;
    }
    let st_bin = "rust_test_st.bin";
    st.save_binary(st_bin);
    let mut st2 = MyStack::new();
    let st_ok = st2.load_binary(st_bin) && st2.pop() == "s1";
    let _ = remove_file(st_bin);

    let mut q = MyQueue::new();
    if !q.empty() || q.pop() != "EMPTY" || q.peek() != "EMPTY" {
        return false;
    }
    q.push(String::from("q1"));
    q.push(String::from("q2"));
    if q.peek() != "q1" || q.pop() != "q1" || q.get_size() != 1 {
        return false;
    }
    let q_txt = "rust_test_q.txt";
    q.save_to_file(q_txt);
    let mut q2 = MyQueue::new();
    let q_ok = q2.load_from_file(q_txt) && q2.pop() == "q2";
    let _ = remove_file(q_txt);
    st_ok && q_ok
}

pub fn test_complete_binary_tree() -> bool {
    let mut tree = CompleteBinaryTree::new();
    if tree.get_size() != 0 || !tree.is_complete() || tree.remove("none") {
        return false;
    }
    tree.insert(String::from("only"));
    if !tree.remove("only") || tree.get_size() != 0 {
        return false;
    }
    for v in ["A", "B", "C", "D", "E", "F", "G"] {
        tree.insert(String::from(v));
    }
    if tree.get_size() != 7
        || !tree.is_complete()
        || !tree.find("E")
        || tree.find_predecessor("D") != "NOT_FOUND"
        || tree.find_successor("D") != "B"
        || tree.find_predecessor("A") != "E"
        || tree.find_successor("G") != "NOT_FOUND"
    {
        return false;
    }
    if !tree.remove("B") || !tree.remove("G") || !tree.is_complete() || tree.get_size() != 5 {
        return false;
    }
    let txt = "rust_test_tree.txt";
    let bin = "rust_test_tree.bin";
    tree.save_to_file(txt);
    tree.save_binary(bin);
    let mut lt = CompleteBinaryTree::new();
    let mut lb = CompleteBinaryTree::new();
    let ok = lt.load_from_file(txt)
        && lb.load_binary(bin)
        && lt.get_size() == 5
        && lb.get_size() == 5
        && lb.is_complete()
        && lb.find("F");
    let _ = remove_file(txt);
    let _ = remove_file(bin);
    ok
}

pub fn test_linear_table() -> bool {
    let mut ht = LinearTable::new();
    if ht.get_size() != 0 || ht.get("k") != "NOT_FOUND" || ht.remove("k") {
        return false;
    }
    for i in 0..60 {
        ht.insert(format!("key{i}"), format!("val{i}"));
    }
    ht.insert(String::from("key5"), String::from("upd5"));
    if ht.get_size() != 60 || ht.get("key5") != "upd5" || !ht.contains("key50") {
        return false;
    }
    for i in 0..20 {
        if !ht.remove(&format!("key{i}")) {
            return false;
        }
    }
    ht.insert(String::from("key0"), String::from("reborn"));
    if ht.get_size() != 41 || ht.get("key0") != "reborn" {
        return false;
    }
    let txt = "rust_test_lt.txt";
    let bin = "rust_test_lt.bin";
    let bad = "rust_test_lt_bad.txt";
    ht.save_to_file(txt);
    ht.save_binary(bin);
    let _ = write(bad, "P\norphan\n");
    let mut lt = LinearTable::new();
    let mut lb = LinearTable::new();
    let ok = lt.load_from_file(txt)
        && lb.load_binary(bin)
        && lt.get_size() == 41
        && lb.get("key59") == "val59"
        && !lt.load_from_file(bad);
    let _ = remove_file(txt);
    let _ = remove_file(bin);
    let _ = remove_file(bad);
    ok
}

pub fn test_double_hash_table() -> bool {
    let mut ht = DoubleHashTable::new();
    if ht.get_size() != 0 || ht.get("k") != "NOT_FOUND" || ht.remove("k") {
        return false;
    }
    for i in 0..80 {
        ht.insert(format!("dh{i}"), format!("val{i}"));
    }
    ht.insert(String::from("dh7"), String::from("upd7"));
    if ht.get_size() != 80 || ht.get("dh7") != "upd7" || !ht.contains("dh79") {
        return false;
    }
    for i in 0..30 {
        if !ht.remove(&format!("dh{i}")) {
            return false;
        }
    }
    ht.insert(String::from("dh0"), String::from("reborn"));
    if ht.get_size() != 51 || ht.get("dh0") != "reborn" {
        return false;
    }
    let txt = "rust_test_dh.txt";
    let bin = "rust_test_dh.bin";
    let bad = "rust_test_dh_bad.txt";
    ht.save_to_file(txt);
    ht.save_binary(bin);
    let _ = write(bad, "H\norphan\n");
    let mut lt = DoubleHashTable::new();
    let mut lb = DoubleHashTable::new();
    let ok = lt.load_from_file(txt)
        && lb.load_binary(bin)
        && lt.get_size() == 51
        && lb.get("dh79") == "val79"
        && !lt.load_from_file(bad);
    let _ = remove_file(txt);
    let _ = remove_file(bin);
    let _ = remove_file(bad);
    ok
}

type TestCase = (&'static str, fn() -> bool);

pub fn run_all_console_tests() -> bool {
    let cases: [TestCase; 7] = [
        ("MyArray: операции и сериализация", test_array),
        ("ForwardList: операции и сериализация", test_forward_list),
        ("DoubleList: операции и сериализация", test_double_list),
        ("MyStack и MyQueue: LIFO/FIFO и файлы", test_stack_queue),
        (
            "CompleteBinaryTree: полнота, удаление и файлы",
            test_complete_binary_tree,
        ),
        (
            "LinearTable: пробирование, удаление и файлы",
            test_linear_table,
        ),
        (
            "DoubleHashTable: двойное хеширование и файлы",
            test_double_hash_table,
        ),
    ];

    println!("=== Запуск модульных тестов (Rust, вариант 15) ===");
    let mut passed = 0usize;
    let total = cases.len();
    for (name, func) in cases {
        let ok = catch_unwind(AssertUnwindSafe(func)).unwrap_or(false);
        if ok {
            passed += 1;
            println!("[пройдено]    {name}");
        } else {
            println!("[не пройдено] {name}");
        }
    }
    let summary = if passed == total {
        "все тесты: пройдено"
    } else {
        "есть тесты: не пройдено"
    };
    println!("Итого: {passed} из {total} — {summary}");
    passed == total
}
