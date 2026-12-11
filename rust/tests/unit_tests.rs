use data_structures::test_runner::{
    test_array, test_complete_binary_tree, test_double_hash_table, test_double_list,
    test_forward_list, test_linear_table, test_stack_queue,
};
use data_structures::MyArray;
use std::fs::{remove_file, write};

fn assert_printed(name: &str, ok: bool) {
    if ok {
        println!("[пройдено]    {name}");
    } else {
        println!("[не пройдено] {name}");
    }
    assert!(ok, "Тест '{name}' не пройден");
}

#[test]
fn array_ops_and_io() {
    assert_printed("MyArray: операции и сериализация", test_array());
}

#[test]
fn forward_list_ops_and_io() {
    assert_printed("ForwardList: операции и сериализация", test_forward_list());
}

#[test]
fn double_list_ops_and_io() {
    assert_printed("DoubleList: операции и сериализация", test_double_list());
}

#[test]
fn stack_and_queue_ops_and_io() {
    assert_printed("MyStack и MyQueue: LIFO/FIFO и файлы", test_stack_queue());
}

#[test]
fn complete_binary_tree_ops_and_io() {
    assert_printed(
        "CompleteBinaryTree: полнота, удаление и файлы",
        test_complete_binary_tree(),
    );
}

#[test]
fn linear_table_ops_and_io() {
    assert_printed(
        "LinearTable: пробирование, удаление и файлы",
        test_linear_table(),
    );
}

#[test]
fn double_hash_table_ops_and_io() {
    assert_printed(
        "DoubleHashTable: двойное хеширование и файлы",
        test_double_hash_table(),
    );
}

#[test]
fn my_array_full_coverage() {
    let mut arr = MyArray::default();
    assert_eq!(arr.length(), 0);
    assert_eq!(arr.get(0), "ERROR: Index out of bounds");
    arr.print();

    arr.insert_at(5, String::from("oob"));
    arr.remove_at(0);
    arr.set(0, String::from("oob"));
    assert_eq!(arr.length(), 0);

    arr.push_back(String::from("first"));
    arr.push_back(String::new());
    arr.push_back(String::from("third"));
    arr.insert_at(1, String::from("second"));
    arr.set(1, String::from("second_upd"));
    arr.set(99, String::from("ignored"));
    assert_eq!(arr.length(), 4);
    assert_eq!(arr.get(1), "second_upd");
    arr.print();

    let cloned = arr.clone();
    assert_eq!(cloned.length(), 4);

    let mut other = MyArray::new();
    other.push_back(String::from("only"));
    arr.swap(&mut other);
    assert_eq!(arr.length(), 1);
    assert_eq!(arr.get(0), "only");
    assert_eq!(other.length(), 4);

    other.remove_at(1);
    other.remove_at(99);
    assert_eq!(other.length(), 3);

    let txt = "cov_arr_test.txt";
    let bin = "cov_arr_test.bin";
    let bad = "cov_arr_bad.bin";
    assert!(other.save_to_file(txt));
    assert!(other.save_binary(bin));

    let mut from_txt = MyArray::new();
    let mut from_bin = MyArray::new();
    assert!(from_txt.load_from_file(txt));
    assert!(from_bin.load_binary(bin));
    assert_eq!(from_txt.get(1), "");
    assert_eq!(from_bin.get(2), "third");

    assert!(write(bad, b"Z\n").is_ok());
    assert!(!from_txt.load_from_file(bad));
    assert!(write(bad, b"Z\x00\x00\x00\x00").is_ok());
    assert!(!from_bin.load_binary(bad));
    assert!(write(bad, b"A\x01\x00\x00\x00\x05\x00\x00\x00ab").is_ok());
    assert!(!from_bin.load_binary(bad));

    other.create();
    assert_eq!(other.length(), 0);

    let _ = remove_file(txt);
    let _ = remove_file(bin);
    let _ = remove_file(bad);
}

#[test]
fn forward_list_full_coverage() {
    use data_structures::ForwardList;
    use std::fs::{remove_file, write};

    let mut list = ForwardList::default();
    assert_eq!(list.get_first(), "EMPTY");
    assert_eq!(list.get_last(), "EMPTY");
    assert!(!list.find("missing"));
    list.print();

    list.pop_front();
    list.pop_back();
    list.remove("missing");
    list.remove_after("missing");
    list.remove_before("missing");
    list.insert_after("missing", String::from("x"));
    list.insert_before("missing", String::from("x"));

    list.push_front(String::from("b"));
    list.push_back(String::from("c"));
    list.insert_before("b", String::from("a"));
    list.insert_after("c", String::from("d"));
    assert_eq!(list.get_first(), "a");
    assert_eq!(list.get_last(), "d");
    list.print();

    let cloned = list.clone();
    assert!(cloned.find("c"));

    list.remove_before("b");
    assert!(!list.find("a"));
    assert_eq!(list.get_first(), "b");

    list.remove_after("d");
    assert_eq!(list.get_last(), "d");

    list.pop_front();
    assert_eq!(list.get_first(), "c");

    let mut other = ForwardList::new();
    other.push_back(String::from("swap_item"));
    list.swap(&mut other);
    assert_eq!(list.get_first(), "swap_item");
    assert!(other.find("c"));

    let txt = "cov_fl_test.txt";
    let bin = "cov_fl_test.bin";
    let bad = "cov_fl_bad.bin";
    assert!(other.save_to_file(txt));
    assert!(other.save_binary(bin));

    let mut loaded_txt = ForwardList::new();
    loaded_txt.push_back(String::from("stale"));
    assert!(loaded_txt.load_from_file(txt));
    assert!(!loaded_txt.find("stale"));
    assert_eq!(loaded_txt.get_first(), "c");

    let mut loaded_bin = ForwardList::new();
    loaded_bin.push_back(String::from("stale"));
    assert!(loaded_bin.load_binary(bin));
    assert!(!loaded_bin.find("stale"));
    assert_eq!(loaded_bin.get_last(), "d");

    assert!(write(bad, b"X\n").is_ok());
    assert!(!loaded_txt.load_from_file(bad));
    assert!(!loaded_txt.load_from_file("cov_fl_missing.txt"));
    assert!(write(bad, b"X\x00\x00\x00\x00").is_ok());
    assert!(!loaded_bin.load_binary(bad));
    assert!(!loaded_bin.load_binary("cov_fl_missing.bin"));

    other.create();
    assert_eq!(other.get_first(), "EMPTY");

    let _ = remove_file(txt);
    let _ = remove_file(bin);
    let _ = remove_file(bad);
}

#[test]
fn double_list_full_coverage() {
    use data_structures::DoubleList;
    use std::fs::{remove_file, write};

    let mut list = DoubleList::default();
    assert_eq!(list.get_first(), "EMPTY");
    assert_eq!(list.get_last(), "EMPTY");
    assert!(!list.find("none"));
    list.print();

    list.pop_front();
    list.pop_back();
    list.remove("none");
    list.remove_after("none");
    list.remove_before("none");
    list.insert_after("none", String::from("x"));
    list.insert_before("none", String::from("x"));

    list.push_back(String::from("b"));
    list.push_front(String::from("a"));
    list.insert_after("b", String::from("c"));
    list.insert_before("c", String::from("b2"));
    assert_eq!(list.get_first(), "a");
    assert_eq!(list.get_last(), "c");
    list.print();

    let cloned = list.clone();
    assert!(cloned.find("b2"));

    list.remove_before("a");
    list.remove_before("b");
    assert!(!list.find("a"));

    list.remove_after("b2");
    list.remove_after("c");
    assert!(!list.find("c"));

    list.remove("b2");
    assert_eq!(list.get_first(), "b");
    assert_eq!(list.get_last(), "b");

    list.push_back(String::from("tail"));
    list.pop_front();
    assert_eq!(list.get_first(), "tail");
    list.pop_back();
    assert_eq!(list.get_first(), "EMPTY");

    list.push_back(String::from("one"));
    list.push_back(String::from("two"));

    let mut other = DoubleList::new();
    other.push_front(String::from("other"));
    list.swap(&mut other);
    assert_eq!(list.get_first(), "other");
    assert_eq!(other.get_last(), "two");

    let txt = "cov_dl_test.txt";
    let bin = "cov_dl_test.bin";
    let bad = "cov_dl_bad.bin";
    assert!(other.save_to_file(txt));
    assert!(other.save_binary(bin));

    let mut loaded_txt = DoubleList::new();
    let mut loaded_bin = DoubleList::new();
    assert!(loaded_txt.load_from_file(txt));
    assert!(loaded_bin.load_binary(bin));
    assert_eq!(loaded_txt.get_first(), "one");
    assert_eq!(loaded_bin.get_last(), "two");

    assert!(write(bad, b"X\n").is_ok());
    assert!(!loaded_txt.load_from_file(bad));
    assert!(!loaded_txt.load_from_file("cov_dl_missing.txt"));
    assert!(write(bad, b"X\x00\x00\x00\x00").is_ok());
    assert!(!loaded_bin.load_binary(bad));
    assert!(!loaded_bin.load_binary("cov_dl_missing.bin"));

    other.create();
    assert_eq!(other.get_first(), "EMPTY");
    assert_eq!(other.get_last(), "EMPTY");

    let _ = remove_file(txt);
    let _ = remove_file(bin);
    let _ = remove_file(bad);
}

#[test]
fn stack_and_queue_full_coverage() {
    use data_structures::{MyQueue, MyStack};
    use std::fs::{remove_file, write};

    let mut st = MyStack::default();
    assert!(st.empty());
    assert_eq!(st.get_size(), 0);
    assert_eq!(st.pop(), "EMPTY");
    assert_eq!(st.peek(), "EMPTY");
    st.print();

    st.push(String::from("a"));
    st.push(String::from("b"));
    st.print();
    let st_clone = st.clone();
    assert_eq!(st_clone.get_size(), 2);

    let mut st_other = MyStack::new();
    st_other.push(String::from("swapped_s"));
    st.swap(&mut st_other);
    assert_eq!(st.peek(), "swapped_s");
    assert_eq!(st_other.peek(), "b");

    let s_txt = "cov_st.txt";
    let s_bin = "cov_st.bin";
    let s_bad = "cov_st_bad.bin";
    assert!(st_other.save_to_file(s_txt));
    assert!(st_other.save_binary(s_bin));

    let mut st_loaded_txt = MyStack::new();
    let mut st_loaded_bin = MyStack::new();
    assert!(st_loaded_txt.load_from_file(s_txt));
    assert!(st_loaded_bin.load_binary(s_bin));
    assert_eq!(st_loaded_txt.pop(), "b");
    assert_eq!(st_loaded_bin.pop(), "b");

    assert!(write(s_bad, b"Z\n").is_ok());
    assert!(!st_loaded_txt.load_from_file(s_bad));
    assert!(write(s_bad, b"Z\x00\x00\x00\x00").is_ok());
    assert!(!st_loaded_bin.load_binary(s_bad));

    st_other.create();
    assert!(st_other.empty());

    let _ = remove_file(s_txt);
    let _ = remove_file(s_bin);
    let _ = remove_file(s_bad);

    let mut q = MyQueue::default();
    assert!(q.empty());
    assert_eq!(q.get_size(), 0);
    assert_eq!(q.pop(), "EMPTY");
    assert_eq!(q.peek(), "EMPTY");
    q.print();

    q.push(String::from("q_one"));
    q.push(String::from("q_two"));
    q.print();
    let q_clone = q.clone();
    assert_eq!(q_clone.get_size(), 2);

    let mut q_other = MyQueue::new();
    q_other.push(String::from("swapped_q"));
    q.swap(&mut q_other);
    assert_eq!(q.peek(), "swapped_q");
    assert_eq!(q_other.peek(), "q_one");

    let q_txt = "cov_q.txt";
    let q_bin = "cov_q.bin";
    let q_bad = "cov_q_bad.bin";
    assert!(q_other.save_to_file(q_txt));
    assert!(q_other.save_binary(q_bin));

    let mut q_loaded_txt = MyQueue::new();
    let mut q_loaded_bin = MyQueue::new();
    assert!(q_loaded_txt.load_from_file(q_txt));
    assert!(q_loaded_bin.load_binary(q_bin));
    assert_eq!(q_loaded_txt.pop(), "q_one");
    assert_eq!(q_loaded_bin.pop(), "q_one");

    assert!(write(q_bad, b"Z\n").is_ok());
    assert!(!q_loaded_txt.load_from_file(q_bad));
    assert!(write(q_bad, b"Z\x00\x00\x00\x00").is_ok());
    assert!(!q_loaded_bin.load_binary(q_bad));

    q_other.create();
    assert!(q_other.empty());

    let _ = remove_file(q_txt);
    let _ = remove_file(q_bin);
    let _ = remove_file(q_bad);
}

#[test]
fn complete_binary_tree_full_coverage() {
    use data_structures::CompleteBinaryTree;
    use std::fs::{remove_file, write};

    let mut tree = CompleteBinaryTree::default();
    assert_eq!(tree.get_size(), 0);
    assert!(tree.is_complete());
    assert_eq!(tree.find_successor("missing"), "NOT_FOUND");
    assert_eq!(tree.find_predecessor("missing"), "NOT_FOUND");
    tree.print_bfs();
    tree.print_tree();

    for v in ["M", "F", "T", "C", "H", "P", "Z", "A", "D"] {
        tree.insert(String::from(v));
    }
    assert_eq!(tree.get_size(), 9);
    assert!(tree.is_complete());
    assert_eq!(tree.find_successor("F"), "H");
    assert_eq!(tree.find_predecessor("T"), "P");
    assert_eq!(tree.find_successor("Z"), "NOT_FOUND");
    assert_eq!(tree.find_predecessor("A"), "NOT_FOUND");

    let cloned = tree.clone();
    assert_eq!(cloned.get_size(), 9);

    tree.print_pre_order();
    tree.print_in_order();
    tree.print_post_order();
    tree.print_bfs();
    tree.print_tree();

    assert!(tree.remove("F"));
    assert!(tree.find("D"));
    assert!(tree.is_complete());
    assert!(!tree.remove("F"));

    let mut other = CompleteBinaryTree::new();
    other.insert(String::from("X"));
    tree.swap(&mut other);
    assert_eq!(tree.get_size(), 1);
    assert!(tree.find("X"));

    let txt = "cov_tree.txt";
    let bin = "cov_tree.bin";
    let bad = "cov_tree_bad.bin";
    assert!(other.save_to_file(txt));
    assert!(other.save_binary(bin));

    let mut lt = CompleteBinaryTree::new();
    let mut lb = CompleteBinaryTree::new();
    assert!(lt.load_from_file(txt));
    assert!(lb.load_binary(bin));
    assert!(lt.find("M"));
    assert!(lb.find("T"));

    assert!(write(bad, b"Z\n").is_ok());
    assert!(!lt.load_from_file(bad));
    assert!(!lt.load_from_file("cov_tree_missing.txt"));
    assert!(write(bad, b"Z\x00\x00\x00\x00").is_ok());
    assert!(!lb.load_binary(bad));
    assert!(!lb.load_binary("cov_tree_missing.bin"));

    other.create();
    assert_eq!(other.get_size(), 0);

    let _ = remove_file(txt);
    let _ = remove_file(bin);
    let _ = remove_file(bad);
}

#[test]
fn hash_tables_and_utils_full_coverage() {
    use data_structures::hash_util::{is_prime, next_prime};
    use data_structures::{DoubleHashTable, LinearTable};
    use std::fs::{remove_file, write};

    assert!(!is_prime(0));
    assert!(!is_prime(1));
    assert!(is_prime(2));
    assert!(!is_prime(9));
    assert!(is_prime(11));
    assert_eq!(next_prime(1), 2);
    assert_eq!(next_prime(8), 11);
    assert_eq!(next_prime(11), 11);

    let mut lt = LinearTable::default();
    assert_eq!(lt.get_size(), 0);
    assert!(!lt.contains("k"));
    assert_eq!(lt.get("k"), "NOT_FOUND");
    assert!(!lt.remove("k"));
    lt.print();

    lt.insert(String::from("alpha"), String::from("1"));
    lt.insert(String::from("beta"), String::from("2"));
    lt.insert(String::from("alpha"), String::from("10"));
    lt.print();
    assert_eq!(lt.get("alpha"), "10");
    assert!(lt.remove("alpha"));
    assert!(!lt.contains("alpha"));
    lt.insert(String::from("alpha"), String::from("20"));
    assert_eq!(lt.get("alpha"), "20");

    let lt_clone = lt.clone();
    assert_eq!(lt_clone.get_size(), 2);

    let mut lt_other = LinearTable::new();
    lt_other.insert(String::from("swapped"), String::from("s_val"));
    lt.swap(&mut lt_other);
    assert_eq!(lt.get("swapped"), "s_val");

    let lt_bin = "cov_lt.bin";
    let lt_bad = "cov_lt_bad.bin";
    assert!(lt_other.save_binary(lt_bin));
    let mut lt_loaded = LinearTable::new();
    assert!(lt_loaded.load_binary(lt_bin));
    assert_eq!(lt_loaded.get("beta"), "2");

    assert!(write(lt_bad, b"Z\x00\x00\x00\x00").is_ok());
    assert!(!lt_loaded.load_binary(lt_bad));
    assert!(!lt_loaded.load_binary("cov_lt_missing.bin"));
    lt_other.create();
    assert_eq!(lt_other.get_size(), 0);
    let _ = remove_file(lt_bin);
    let _ = remove_file(lt_bad);

    let mut dh = DoubleHashTable::default();
    assert_eq!(dh.get_size(), 0);
    assert!(!dh.contains("k"));
    assert_eq!(dh.get("k"), "NOT_FOUND");
    assert!(!dh.remove("k"));
    dh.print();

    dh.insert(String::from("one"), String::from("v1"));
    dh.insert(String::from("two"), String::from("v2"));
    dh.insert(String::from("one"), String::from("v1_new"));
    dh.print();
    assert_eq!(dh.get("one"), "v1_new");
    assert!(dh.remove("one"));
    assert!(!dh.contains("one"));
    dh.insert(String::from("one"), String::from("v1_again"));
    assert_eq!(dh.get("one"), "v1_again");

    let dh_clone = dh.clone();
    assert_eq!(dh_clone.get_size(), 2);

    let mut dh_other = DoubleHashTable::new();
    dh_other.insert(String::from("dh_swapped"), String::from("dh_val"));
    dh.swap(&mut dh_other);
    assert_eq!(dh.get("dh_swapped"), "dh_val");

    let dh_bin = "cov_dh.bin";
    let dh_bad = "cov_dh_bad.bin";
    assert!(dh_other.save_binary(dh_bin));
    let mut dh_loaded = DoubleHashTable::new();
    assert!(dh_loaded.load_binary(dh_bin));
    assert_eq!(dh_loaded.get("two"), "v2");

    assert!(write(dh_bad, b"Z\x00\x00\x00\x00").is_ok());
    assert!(!dh_loaded.load_binary(dh_bad));
    assert!(!dh_loaded.load_binary("cov_dh_missing.bin"));
    dh_other.create();
    assert_eq!(dh_other.get_size(), 0);
    let _ = remove_file(dh_bin);
    let _ = remove_file(dh_bad);
}