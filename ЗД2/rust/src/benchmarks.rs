use std::hint::black_box;
use std::time::Instant;

use task2_rust::array::Array;
use task2_rust::complete_binary_tree::CompleteBinaryTree;
use task2_rust::doubly_linked_list::DoublyLinkedList;
use task2_rust::hash_table::{CollisionMode, HashTable};
use task2_rust::one_linked_list::OneLinkedList;
use task2_rust::queue::Queue;
use task2_rust::stack::Stack;

fn measure_ms<F: FnMut()>(mut f: F) -> f64 {
    let t0 = Instant::now();
    f();
    t0.elapsed().as_secs_f64() * 1000.0
}

fn print_row(name: &str, ops: usize, ms: f64) {
    let ns_per_op = if ops > 0 {
        ms * 1_000_000.0 / ops as f64
    } else {
        0.0
    };
    println!("{name:<38}{ops:>12}{ms:>14.3}{ns_per_op:>16.1}");
}

pub fn run_benchmarks() {
    println!("================================================================================");
    println!(" ЛР3. Задание 2 — Benchmark производительности структур данных (Rust)");
    println!("================================================================================");
    println!(
        "{:<38}{:>12}{:>14}{:>16}",
        "Operation", "Ops", "Time (ms)", "ns / op"
    );
    println!("{}", "-".repeat(80));

    const N_FAST: usize = 20_000;
    const N_LIST: usize = 3_000;
    const N_TREE: usize = 1_500;

    // 1. Array
    {
        let mut arr = Array::new();
        let ms_push = measure_ms(|| {
            for i in 0..N_FAST {
                arr.push_back(i);
            }
        });
        print_row("Array::push_back", N_FAST, ms_push);

        let ms_get = measure_ms(|| {
            let mut acc = 0usize;
            for i in 0..N_FAST {
                if let Some(v) = arr.get((i * 7919) % N_FAST) {
                    acc = acc.wrapping_add(*v);
                }
            }
            black_box(acc);
        });
        print_row("Array::get (random)", N_FAST, ms_get);

        let mut front_arr = Array::new();
        let ms_ins = measure_ms(|| {
            for i in 0..N_LIST {
                let _ = front_arr.insert(0, i);
            }
        });
        print_row("Array::insert(0)", N_LIST, ms_ins);
    }

    // 2. OneLinkedList
    {
        let mut list = OneLinkedList::new();
        let ms_pf = measure_ms(|| {
            for i in 0..N_FAST {
                list.push_front(i);
            }
        });
        print_row("OneLinkedList::push_front", N_FAST, ms_pf);

        let ms_pop = measure_ms(|| while list.pop_front().is_some() {});
        print_row("OneLinkedList::pop_front", N_FAST, ms_pop);
    }

    // 3. DoublyLinkedList
    {
        let mut list = DoublyLinkedList::new();
        let ms_pb = measure_ms(|| {
            for i in 0..N_FAST {
                list.push_back(i);
            }
        });
        print_row("DoublyLinkedList::push_back", N_FAST, ms_pb);

        let ms_pop = measure_ms(|| while list.pop_back().is_some() {});
        print_row("DoublyLinkedList::pop_back", N_FAST, ms_pop);
    }

    // 4. Stack & Queue
    {
        let mut st = Stack::new();
        let ms_st = measure_ms(|| {
            for i in 0..N_FAST {
                st.push(i);
            }
            while st.pop().is_some() {}
        });
        print_row("Stack::push + pop", N_FAST * 2, ms_st);

        let mut q = Queue::new();
        let ms_q = measure_ms(|| {
            for i in 0..N_FAST {
                q.push(i);
            }
            while q.pop().is_some() {}
        });
        print_row("Queue::push + pop", N_FAST * 2, ms_q);
    }

    // 5. HashTable (LP vs DH)
    {
        const HT_CAP: usize = 10_007;
        const HT_N: usize = 8_000;
        let mut lp = HashTable::with_options(HT_CAP, CollisionMode::LinearProbing, false);
        let mut dh = HashTable::with_options(HT_CAP, CollisionMode::DoubleHashing, false);

        let ms_lp_ins = measure_ms(|| {
            for i in 0..HT_N {
                lp.insert(i * 37 + 11, i);
            }
        });
        let ms_dh_ins = measure_ms(|| {
            for i in 0..HT_N {
                dh.insert(i * 37 + 11, i);
            }
        });
        print_row("HashTable(LP)::insert (alpha~0.8)", HT_N, ms_lp_ins);
        print_row("HashTable(DH)::insert (alpha~0.8)", HT_N, ms_dh_ins);

        let ms_lp_find = measure_ms(|| {
            for i in 0..HT_N {
                black_box(lp.get(&(i * 37 + 11)));
            }
        });
        let ms_dh_find = measure_ms(|| {
            for i in 0..HT_N {
                black_box(dh.get(&(i * 37 + 11)));
            }
        });
        print_row("HashTable(LP)::get (alpha~0.8)", HT_N, ms_lp_find);
        print_row("HashTable(DH)::get (alpha~0.8)", HT_N, ms_dh_find);
    }

    // 6. CompleteBinaryTree
    {
        let mut tree = CompleteBinaryTree::new();
        let ms_ins = measure_ms(|| {
            for i in 0..N_TREE {
                tree.insert(i as f64);
            }
        });
        print_row("CompleteBinaryTree::insert", N_TREE, ms_ins);

        let ms_search = measure_ms(|| {
            for i in 0..N_TREE {
                black_box(tree.search(i as f64));
            }
        });
        print_row("CompleteBinaryTree::search", N_TREE, ms_search);

        let ms_check = measure_ms(|| {
            for _ in 0..200 {
                black_box(tree.is_complete());
            }
        });
        print_row("CompleteBinaryTree::is_complete", 200, ms_check);
    }

    println!("==================================================================================");
}
