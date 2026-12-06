use std::io::Cursor;

use task3_rust::array::Array;
use task3_rust::complete_binary_tree::CompleteBinaryTree;
use task3_rust::database::Database;
use task3_rust::doubly_linked_list::DoublyLinkedList;
use task3_rust::hash_table::{CollisionMode, HashTable};
use task3_rust::one_linked_list::OneLinkedList;
use task3_rust::queue::Queue;
use task3_rust::serialization::{BinarySerializer, TextSerializer};
use task3_rust::stack::Stack;
use task3_rust::value::Value;

#[test]
fn test_binary_individual_structures_roundtrip() {
    let mut arr = Array::new();
    arr.push_back(Value::Number(42.0));
    arr.push_back(Value::Text("abc\n\"def\"".to_string()));
    let mut buf = Vec::new();
    BinarySerializer::serialize_array(&mut buf, &arr).unwrap();
    let arr2 = BinarySerializer::deserialize_array(&mut Cursor::new(buf)).unwrap();
    assert_eq!(arr.to_vec(), arr2.to_vec());

    let mut sl = OneLinkedList::new();
    sl.push_back(Value::Text("one".to_string()));
    sl.push_back(Value::Number(2.5));
    let mut buf = Vec::new();
    BinarySerializer::serialize_one_linked_list(&mut buf, &sl).unwrap();
    let sl2 = BinarySerializer::deserialize_one_linked_list(&mut Cursor::new(buf)).unwrap();
    assert_eq!(sl.to_vec(), sl2.to_vec());

    let mut dl = DoublyLinkedList::new();
    dl.push_back(Value::Number(10.0));
    dl.push_front(Value::Number(5.0));
    let mut buf = Vec::new();
    BinarySerializer::serialize_doubly_linked_list(&mut buf, &dl).unwrap();
    let dl2 = BinarySerializer::deserialize_doubly_linked_list(&mut Cursor::new(buf)).unwrap();
    assert_eq!(dl.to_vec(), dl2.to_vec());

    let mut st = Stack::new();
    st.push(Value::Text("bottom".to_string()));
    st.push(Value::Text("top".to_string()));
    let mut buf = Vec::new();
    BinarySerializer::serialize_stack(&mut buf, &st).unwrap();
    let st2 = BinarySerializer::deserialize_stack(&mut Cursor::new(buf)).unwrap();
    assert_eq!(st.to_vec_bottom_to_top(), st2.to_vec_bottom_to_top());

    let mut q = Queue::new();
    q.push(Value::Number(1.0));
    q.push(Value::Number(2.0));
    let mut buf = Vec::new();
    BinarySerializer::serialize_queue(&mut buf, &q).unwrap();
    let q2 = BinarySerializer::deserialize_queue(&mut Cursor::new(buf)).unwrap();
    assert_eq!(q.to_vec(), q2.to_vec());

    let mut ht = HashTable::new(17, CollisionMode::DoubleHashing);
    ht.insert("a".to_string(), Value::Number(100.0));
    ht.insert("b".to_string(), Value::Text("val".to_string()));
    let mut buf = Vec::new();
    BinarySerializer::serialize_hash_table(&mut buf, &ht).unwrap();
    let ht2 = BinarySerializer::deserialize_hash_table(&mut Cursor::new(buf)).unwrap();
    assert_eq!(ht2.get("a"), Some(&Value::Number(100.0)));
    assert_eq!(ht2.get("b"), Some(&Value::Text("val".to_string())));

    let mut tree = CompleteBinaryTree::new();
    for i in 1..=6 {
        tree.insert(i as f64);
    }
    let mut buf = Vec::new();
    BinarySerializer::serialize_tree(&mut buf, &tree).unwrap();
    let tree2 = BinarySerializer::deserialize_tree(&mut Cursor::new(buf)).unwrap();
    assert_eq!(tree.to_bfs_vec(), tree2.to_bfs_vec());
    assert!(tree2.is_complete());
}

#[test]
fn test_text_and_binary_database_roundtrip() {
    let mut db = Database::new();
    let mut modified = false;
    db.execute_query("MPUSH_BACK arr 10", &mut modified);
    db.execute_query("MPUSH_BACK arr \"spaced value\"", &mut modified);
    db.execute_query("FPUSH_BACK fl item1", &mut modified);
    db.execute_query("LPUSH_BACK dl item2", &mut modified);
    db.execute_query("SPUSH st s1", &mut modified);
    db.execute_query("QPUSH q q1", &mut modified);
    db.execute_query("HSET ht key 99", &mut modified);
    db.execute_query("TINSERT tr 10", &mut modified);
    db.execute_query("TINSERT tr 20", &mut modified);

    let bin_path = "zd3_integ_test.bin";
    let txt_path = "zd3_integ_test.txt";
    BinarySerializer::save_database(&db, bin_path).unwrap();
    TextSerializer::save_database(&db, txt_path).unwrap();

    let mut db_bin = Database::new();
    let mut db_txt = Database::new();
    BinarySerializer::load_database(&mut db_bin, bin_path).unwrap();
    TextSerializer::load_database(&mut db_txt, txt_path).unwrap();

    assert_eq!(
        db_bin.arrays().get("arr").map(Array::to_vec),
        db_txt.arrays().get("arr").map(Array::to_vec)
    );
    assert_eq!(
        db_bin.hash_tables().get("ht").and_then(|h| h.get("key")),
        Some(&Value::Number(99.0))
    );
    assert_eq!(
        db_txt
            .trees()
            .get("tree")
            .or_else(|| db_txt.trees().get("tr"))
            .map(|t| t.to_bfs_vec()),
        Some(vec![10.0, 20.0])
    );

    let _ = std::fs::remove_file(bin_path);
    let _ = std::fs::remove_file(txt_path);
}
