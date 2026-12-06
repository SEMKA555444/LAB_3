use task2_rust::array::Array;
use task2_rust::complete_binary_tree::CompleteBinaryTree;
use task2_rust::database::Database;
use task2_rust::doubly_linked_list::DoublyLinkedList;
use task2_rust::hash_table::{CollisionMode, HashTable};
use task2_rust::one_linked_list::OneLinkedList;
use task2_rust::queue::Queue;
use task2_rust::stack::Stack;
use task2_rust::value::{format_token, tokenize, Value};

#[test]
fn test_array_operations() {
    let mut arr = Array::with_capacity(0);
    assert!(arr.is_empty());
    assert!(arr.capacity() >= 1);
    assert!(arr.pop_back().is_none());
    assert!(arr.erase(0).is_err());
    assert!(arr.set(0, 10).is_err());
    assert!(arr.insert(1, 5).is_err());

    arr.push_back(10);
    arr.push_back(20);
    arr.push_back(30);
    assert!(arr.insert(1, 15).is_ok());
    assert!(arr.set(2, 25).is_ok());
    assert_eq!(arr.get(1), Some(&15));
    assert_eq!(arr.to_vec(), vec![10, 15, 25, 30]);
    assert_eq!(arr.erase(1).ok(), Some(15));
    assert_eq!(arr.pop_back(), Some(30));
    assert_eq!(arr.len(), 2);
    arr.clear();
    assert!(arr.is_empty());
}

#[test]
fn test_one_linked_list_operations() {
    let mut list = OneLinkedList::new();
    assert!(list.is_empty());
    assert!(list.pop_front().is_none());
    assert!(list.pop_back().is_none());
    assert!(!list.insert_before(&1, 2));
    assert!(!list.insert_after(&1, 2));
    assert!(!list.remove_before(&1));
    assert!(!list.remove_after(&1));

    list.push_back(10);
    assert_eq!(list.pop_back(), Some(10));

    list.push_back(20);
    list.push_front(10);
    list.push_back(30);
    assert!(list.insert_before(&10, 5));
    assert!(list.insert_before(&20, 15));
    assert!(list.insert_after(&30, 35));
    assert!(list.insert_after(&20, 25));
    assert_eq!(list.to_vec(), vec![5, 10, 15, 20, 25, 30, 35]);

    assert_eq!(list.get_at(3), Some(&20));
    assert_eq!(list.search_by_value(&25), Some(4));
    assert!(!list.remove_before(&5));
    assert!(list.remove_before(&10));
    assert!(list.remove_before(&25));
    assert!(list.remove_after(&30));
    assert!(list.remove_after(&15));
    assert!(!list.remove_after(&30));

    list.push_front(15);
    list.push_back(15);
    assert_eq!(list.remove_by_value(&15), 3);
    assert_eq!(list.remove_by_value(&999), 0);
    list.print();
    list.print_reverse();
    list.print_ascending();
    list.print_descending();
    list.clear();
    assert!(list.is_empty());
}

#[test]
fn test_doubly_linked_list_operations() {
    let mut list = DoublyLinkedList::new();
    assert!(list.is_empty());
    assert!(list.pop_front().is_none());
    assert!(list.pop_back().is_none());
    assert!(!list.insert_before(&1, 2));
    assert!(!list.insert_after(&1, 2));
    assert!(!list.remove_before(&1));
    assert!(!list.remove_after(&1));

    list.push_front(10);
    assert_eq!(list.pop_front(), Some(10));

    list.push_back(20);
    list.push_front(10);
    list.push_back(30);
    assert!(list.insert_before(&10, 5));
    assert!(list.insert_before(&20, 15));
    assert!(list.insert_after(&30, 35));
    assert!(list.insert_after(&20, 25));
    assert_eq!(list.to_vec(), vec![5, 10, 15, 20, 25, 30, 35]);

    assert_eq!(list.get_at(4), Some(&25));
    assert_eq!(list.search_by_value(&15), Some(2));
    assert!(!list.remove_before(&5));
    assert!(list.remove_before(&10));
    assert!(list.remove_before(&25));
    assert!(list.remove_after(&30));
    assert!(list.remove_after(&15));
    assert!(!list.remove_after(&30));

    list.push_front(30);
    list.push_back(30);
    assert_eq!(list.remove_by_value(&30), 3);
    assert_eq!(list.pop_back(), Some(15));
    list.print();
    list.print_reverse();
    list.print_ascending();
    list.print_descending();
    list.clear();
    assert!(list.is_empty());
}

#[test]
fn test_stack_and_queue_operations() {
    let mut st = Stack::new();
    assert!(st.is_empty());
    assert!(st.pop().is_none());
    assert!(st.top().is_none());
    st.push(1);
    st.push(2);
    st.push(3);
    assert_eq!(st.size(), 3);
    assert_eq!(st.top(), Some(&3));
    assert_eq!(st.to_vec_bottom_to_top(), vec![1, 2, 3]);
    assert_eq!(st.pop(), Some(3));
    st.print();
    st.clear();
    assert!(st.is_empty());

    let mut q = Queue::new();
    assert!(q.is_empty());
    assert!(q.pop().is_none());
    assert!(q.front().is_none());
    q.push("a");
    q.push("b");
    q.push("c");
    assert_eq!(q.size(), 3);
    assert_eq!(q.front(), Some(&"a"));
    assert_eq!(q.to_vec(), vec!["a", "b", "c"]);
    assert_eq!(q.pop(), Some("a"));
    q.print();
    q.clear();
    assert!(q.is_empty());
}

#[test]
fn test_hash_table_lp_dh_and_rehash() {
    let mut lp = HashTable::with_options(5, CollisionMode::LinearProbing, false);
    assert!(lp.is_empty());
    assert!(!lp.remove(&1));
    assert_eq!(lp.collision_mode(), CollisionMode::LinearProbing);
    assert!(lp.insert(1, 100));
    assert!(lp.insert(6, 600));
    assert!(lp.insert(11, 1100));
    assert!(lp.insert(6, 650));
    assert_eq!(lp.find_counted(&6), Some(650));
    assert!(lp.remove(&6));
    assert!(!lp.remove(&6));
    assert!(lp.find_counted(&6).is_none());
    assert!(lp.insert(16, 1600));
    assert!(lp.contains(&16));
    assert!(lp.total_insert_probes() > 0);
    assert!(lp.total_find_probes() > 0);

    let mut dh = HashTable::new(5, CollisionMode::DoubleHashing);
    for i in 0..40 {
        assert!(dh.insert(format!("k_{i}"), i * 3));
    }
    assert_eq!(dh.size(), 40);
    assert!(dh.capacity() >= 40);
    assert!(dh.load_factor() <= 0.8);
    assert_eq!(dh.find("k_27"), Some(81));
    for i in 0..20 {
        assert!(dh.remove(&format!("k_{i}")));
    }
    for i in 40..65 {
        assert!(dh.insert(format!("k_{i}"), i * 3));
    }
    dh.clear();
    assert!(dh.is_empty());
}

#[test]
fn test_complete_binary_tree_operations() {
    let empty = CompleteBinaryTree::new();
    assert!(empty.is_empty());
    assert!(empty.is_complete());
    assert!(!empty.search(1.0));
    assert!(empty.find_successor(1.0).is_none());
    assert!(empty.find_predecessor(1.0).is_none());

    let mut single = CompleteBinaryTree::new();
    single.insert(42.0);
    assert!(!single.remove(99.0));
    assert!(single.remove(42.0));
    assert!(single.is_empty());

    let mut tree = CompleteBinaryTree::new();
    for i in 1..=7 {
        tree.insert((i * 10) as f64);
    }
    assert_eq!(tree.size(), 7);
    assert!(tree.is_complete());
    assert!(tree.search(50.0));
    assert!(!tree.search(999.0));
    assert_eq!(
        tree.to_bfs_vec(),
        vec![10.0, 20.0, 30.0, 40.0, 50.0, 60.0, 70.0]
    );
    assert_eq!(
        tree.to_preorder_vec(),
        vec![10.0, 20.0, 40.0, 50.0, 30.0, 60.0, 70.0]
    );
    assert_eq!(
        tree.to_inorder_vec(),
        vec![40.0, 20.0, 50.0, 10.0, 60.0, 30.0, 70.0]
    );
    assert_eq!(
        tree.to_postorder_vec(),
        vec![40.0, 50.0, 20.0, 60.0, 70.0, 30.0, 10.0]
    );
    assert_eq!(tree.find_successor(20.0), Some(50.0));
    assert!(tree.find_successor(70.0).is_none());
    assert_eq!(tree.find_predecessor(50.0), Some(20.0));
    assert!(tree.find_predecessor(40.0).is_none());

    assert!(tree.remove(20.0));
    assert!(!tree.search(20.0));
    assert!(tree.is_complete());
    let cloned = tree.clone();
    assert_eq!(cloned.size(), tree.size());
    tree.clear();
    assert!(tree.is_empty());
    assert_eq!(cloned.size(), 6);
}

#[test]
fn test_value_and_database_queries() {
    let n = Value::parse("42.5");
    let s = Value::parse("hello");
    assert!(n < s);
    assert_eq!(format_token("hello world"), "\"hello world\"");
    assert_eq!(tokenize("HSET h 'my key' \"a\\\"b\"").len(), 4);

    let mut db = Database::new();
    let mut modified = false;
    let cmds = [
        "MPUSH_BACK arr 10",
        "MINSERT arr 0 5",
        "MGET arr 1",
        "MSET arr 1 15",
        "MLEN arr",
        "MDEL arr 0",
        "FPUSH_BACK fl 10",
        "FPUSH_FRONT fl 5",
        "FINSERT_BEFORE fl 10 7",
        "FINSERT_AFTER fl 10 20",
        "FGET fl 1",
        "FSEARCH fl 7",
        "FLEN fl",
        "FDEL_BEFORE fl 10",
        "FDEL_AFTER fl 10",
        "FDEL fl 5",
        "FPOP_FRONT fl",
        "FPOP_BACK fl",
        "LPUSH_BACK dl 10",
        "LPUSH_FRONT dl 5",
        "LINSERT_BEFORE dl 10 7",
        "LINSERT_AFTER dl 10 20",
        "LGET dl 1",
        "LSEARCH dl 7",
        "LLEN dl",
        "LDEL_BEFORE dl 10",
        "LDEL_AFTER dl 10",
        "LDEL dl 5",
        "LPOP_FRONT dl",
        "LPOP_BACK dl",
        "SPUSH st 1",
        "SPUSH st 2",
        "STOP st",
        "SSIZE st",
        "SPOP st",
        "QPUSH q 1",
        "QPUSH q 2",
        "QFRONT q",
        "QSIZE q",
        "QPOP q",
        "HSET ht k1 v1",
        "HSET ht k2 99",
        "HGET ht k1",
        "HCONTAINS ht k1",
        "HSIZE ht",
        "HDEL ht k2",
        "TINSERT tr 10",
        "TINSERT tr 20",
        "TINSERT tr 30",
        "ISMEMBER tr 20",
        "TISCOMPLETE tr",
        "TSIZE tr",
        "TGET tr INORDER",
        "TSUCC tr 20",
        "TPRED tr 10",
        "TDEL tr",
        "TDEL tr 20",
        "PRINT arr",
        "PRINT ht",
        "PRINT tr",
    ];
    for c in cmds {
        assert!(db.execute_query(c, &mut modified), "Failed query: {c}");
    }
    assert!(!db.execute_query("UNKNOWN_CMD x", &mut modified));
    assert!(!db.execute_query("MGET arr 999", &mut modified));
    assert!(!db.execute_query("HGET ht missing", &mut modified));
    assert!(!db.execute_query("TINSERT tr bad", &mut modified));

    let path = "zd2_rust_unit_tmp.data";
    assert!(db.save_file(path).is_ok());
    let mut reloaded = Database::new();
    assert!(reloaded.load_file(path).is_ok());
    assert_eq!(reloaded.arrays().get("arr").map(Array::len), Some(1));
    assert!(reloaded
        .hash_tables()
        .get("ht")
        .is_some_and(|h| h.contains("k1")));
    assert!(reloaded.trees().get("tr").is_some_and(|t| t.search(10.0)));
    let _ = std::fs::remove_file(path);
}
