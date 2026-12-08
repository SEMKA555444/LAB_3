use data_structures::test_runner::{
    test_array, test_complete_binary_tree, test_double_hash_table, test_double_list,
    test_forward_list, test_linear_table, test_stack_queue,
};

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
