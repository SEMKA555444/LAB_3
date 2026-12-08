use data_structures::{
    CompleteBinaryTree, DoubleHashTable, DoubleList, ForwardList, LinearTable, MyArray, MyQueue,
    MyStack,
};
use std::hint::black_box;
use std::time::Instant;

fn measure<F: FnMut()>(name: &str, n: usize, mut f: F) {
    let start = Instant::now();
    f();
    let ms = start.elapsed().as_secs_f64() * 1000.0;
    println!("{name:<16} n={n:>5} : {ms:.3} ms");
}

fn main() {
    println!("=== Rust Benchmark (Variant 15) ===");
    for n in [100usize, 1000, 10000] {
        measure("MyArray", n, || {
            let mut arr = MyArray::new();
            for i in 0..n {
                arr.push_back(format!("v{i}"));
            }
            for i in 0..n {
                black_box(arr.get(i));
            }
        });
        measure("ForwardList", n, || {
            let mut list = ForwardList::new();
            for i in 0..n {
                list.push_front(format!("v{i}"));
            }
            for _ in 0..n {
                list.pop_front();
            }
        });
        measure("DoubleList", n, || {
            let mut list = DoubleList::new();
            for i in 0..n {
                list.push_back(format!("v{i}"));
            }
            for _ in 0..n {
                list.pop_back();
            }
        });
        measure("MyStack", n, || {
            let mut st = MyStack::new();
            for i in 0..n {
                st.push(format!("v{i}"));
            }
            while !st.empty() {
                black_box(st.pop());
            }
        });
        measure("MyQueue", n, || {
            let mut q = MyQueue::new();
            for i in 0..n {
                q.push(format!("v{i}"));
            }
            while !q.empty() {
                black_box(q.pop());
            }
        });
        measure("LinearTable", n, || {
            let mut ht = LinearTable::new();
            for i in 0..n {
                ht.insert(format!("k{i}"), format!("v{i}"));
            }
            for i in 0..n {
                black_box(ht.get(&format!("k{i}")));
            }
        });
        measure("DoubleHashTable", n, || {
            let mut ht = DoubleHashTable::new();
            for i in 0..n {
                ht.insert(format!("k{i}"), format!("v{i}"));
            }
            for i in 0..n {
                black_box(ht.get(&format!("k{i}")));
            }
        });
    }

    for n in [100usize, 500, 1000] {
        measure("CompleteTree", n, || {
            let mut tree = CompleteBinaryTree::new();
            for i in 0..n {
                tree.insert(format!("n{i}"));
            }
            black_box(tree.find(&format!("n{}", n / 2)));
        });
    }
}
