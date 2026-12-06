use std::collections::BTreeMap;
use std::fs::{File, OpenOptions};
use std::io::{self, BufRead, BufReader, Write};

use crate::array::Array;
use crate::complete_binary_tree::CompleteBinaryTree;
use crate::doubly_linked_list::DoublyLinkedList;
use crate::hash_table::{CollisionMode, HashTable};
use crate::one_linked_list::OneLinkedList;
use crate::queue::Queue;
use crate::stack::Stack;
use crate::value::{format_token, tokenize, Value};

#[derive(Default)]
pub struct Database {
    arrays: BTreeMap<String, Array<Value>>,
    single_lists: BTreeMap<String, OneLinkedList<Value>>,
    double_lists: BTreeMap<String, DoublyLinkedList<Value>>,
    stacks: BTreeMap<String, Stack<Value>>,
    queues: BTreeMap<String, Queue<Value>>,
    hash_tables: BTreeMap<String, HashTable<String, Value>>,
    trees: BTreeMap<String, CompleteBinaryTree>,
}

impl Database {
    pub fn new() -> Self {
        Self::default()
    }

    pub fn arrays(&self) -> &BTreeMap<String, Array<Value>> {
        &self.arrays
    }

    pub fn single_lists(&self) -> &BTreeMap<String, OneLinkedList<Value>> {
        &self.single_lists
    }

    pub fn double_lists(&self) -> &BTreeMap<String, DoublyLinkedList<Value>> {
        &self.double_lists
    }

    pub fn stacks(&self) -> &BTreeMap<String, Stack<Value>> {
        &self.stacks
    }

    pub fn queues(&self) -> &BTreeMap<String, Queue<Value>> {
        &self.queues
    }

    pub fn hash_tables(&self) -> &BTreeMap<String, HashTable<String, Value>> {
        &self.hash_tables
    }

    pub fn trees(&self) -> &BTreeMap<String, CompleteBinaryTree> {
        &self.trees
    }

    pub fn clear_all(&mut self) {
        self.arrays.clear();
        self.single_lists.clear();
        self.double_lists.clear();
        self.stacks.clear();
        self.queues.clear();
        self.hash_tables.clear();
        self.trees.clear();
    }

    pub fn arrays_mut(&mut self) -> &mut BTreeMap<String, Array<Value>> {
        &mut self.arrays
    }

    pub fn single_lists_mut(&mut self) -> &mut BTreeMap<String, OneLinkedList<Value>> {
        &mut self.single_lists
    }

    pub fn double_lists_mut(&mut self) -> &mut BTreeMap<String, DoublyLinkedList<Value>> {
        &mut self.double_lists
    }

    pub fn stacks_mut(&mut self) -> &mut BTreeMap<String, Stack<Value>> {
        &mut self.stacks
    }

    pub fn queues_mut(&mut self) -> &mut BTreeMap<String, Queue<Value>> {
        &mut self.queues
    }

    pub fn hash_tables_mut(&mut self) -> &mut BTreeMap<String, HashTable<String, Value>> {
        &mut self.hash_tables
    }

    pub fn trees_mut(&mut self) -> &mut BTreeMap<String, CompleteBinaryTree> {
        &mut self.trees
    }

    pub fn load_file(&mut self, filename: &str) -> io::Result<()> {
        let file = match File::open(filename) {
            Ok(f) => f,
            Err(e) if e.kind() == io::ErrorKind::NotFound => return Ok(()),
            Err(e) => return Err(e),
        };

        self.arrays.clear();
        self.single_lists.clear();
        self.double_lists.clear();
        self.stacks.clear();
        self.queues.clear();
        self.hash_tables.clear();
        self.trees.clear();

        let reader = BufReader::new(file);
        for line_res in reader.lines() {
            let line = line_res?;
            let trimmed = line.trim();
            if trimmed.is_empty() || trimmed.starts_with('#') {
                continue;
            }
            let tokens = tokenize(trimmed);
            if tokens.len() < 2 {
                continue;
            }
            let kind = tokens[0].to_uppercase();
            let name = tokens[1].clone();

            match kind.as_str() {
                "M" | "ARRAY" => {
                    let arr = self.arrays.entry(name).or_default();
                    for tok in &tokens[2..] {
                        arr.push_back(Value::parse(tok));
                    }
                }
                "F" | "SLIST" => {
                    let list = self.single_lists.entry(name).or_default();
                    for tok in &tokens[2..] {
                        list.push_back(Value::parse(tok));
                    }
                }
                "L" | "DLIST" => {
                    let list = self.double_lists.entry(name).or_default();
                    for tok in &tokens[2..] {
                        list.push_back(Value::parse(tok));
                    }
                }
                "S" | "STACK" => {
                    let st = self.stacks.entry(name).or_default();
                    for tok in &tokens[2..] {
                        st.push(Value::parse(tok));
                    }
                }
                "Q" | "QUEUE" => {
                    let q = self.queues.entry(name).or_default();
                    for tok in &tokens[2..] {
                        q.push(Value::parse(tok));
                    }
                }
                "H" | "HASH" => {
                    let mut mode = CollisionMode::DoubleHashing;
                    let mut start = 2;
                    if tokens.len() >= 3 && (tokens[2] == "LP" || tokens[2] == "DH") {
                        mode = if tokens[2] == "LP" {
                            CollisionMode::LinearProbing
                        } else {
                            CollisionMode::DoubleHashing
                        };
                        start = 3;
                    }
                    let ht = self
                        .hash_tables
                        .entry(name)
                        .or_insert_with(|| HashTable::new(17, mode));
                    let mut i = start;
                    while i + 1 < tokens.len() {
                        ht.insert(tokens[i].clone(), Value::parse(&tokens[i + 1]));
                        i += 2;
                    }
                }
                "T" | "TREE" => {
                    let tree = self.trees.entry(name).or_default();
                    for tok in &tokens[2..] {
                        if let Some(num) = Value::parse_f64_strict(tok) {
                            tree.insert(num);
                        }
                    }
                }
                _ => {}
            }
        }
        Ok(())
    }

    pub fn save_file(&self, filename: &str) -> io::Result<()> {
        let mut file = OpenOptions::new()
            .write(true)
            .create(true)
            .truncate(true)
            .open(filename)?;

        writeln!(file, "# DBMS Data File (LR3 OOP Rust)")?;

        for (name, arr) in &self.arrays {
            if arr.is_empty() {
                continue;
            }
            write!(file, "M {}", format_token(name))?;
            for v in arr.as_slice() {
                write!(file, " {}", v.format_for_file())?;
            }
            writeln!(file)?;
        }

        for (name, list) in &self.single_lists {
            if list.is_empty() {
                continue;
            }
            write!(file, "F {}", format_token(name))?;
            for v in list.to_vec() {
                write!(file, " {}", v.format_for_file())?;
            }
            writeln!(file)?;
        }

        for (name, list) in &self.double_lists {
            if list.is_empty() {
                continue;
            }
            write!(file, "L {}", format_token(name))?;
            for v in list.to_vec() {
                write!(file, " {}", v.format_for_file())?;
            }
            writeln!(file)?;
        }

        for (name, st) in &self.stacks {
            if st.is_empty() {
                continue;
            }
            write!(file, "S {}", format_token(name))?;
            for v in st.to_vec_bottom_to_top() {
                write!(file, " {}", v.format_for_file())?;
            }
            writeln!(file)?;
        }

        for (name, q) in &self.queues {
            if q.is_empty() {
                continue;
            }
            write!(file, "Q {}", format_token(name))?;
            for v in q.to_vec() {
                write!(file, " {}", v.format_for_file())?;
            }
            writeln!(file)?;
        }

        for (name, ht) in &self.hash_tables {
            if ht.is_empty() {
                continue;
            }
            let mode = match ht.collision_mode() {
                CollisionMode::LinearProbing => "LP",
                CollisionMode::DoubleHashing => "DH",
            };
            write!(file, "H {} {mode}", format_token(name))?;
            for (k, v) in ht.entries() {
                write!(file, " {} {}", format_token(&k), v.format_for_file())?;
            }
            writeln!(file)?;
        }

        for (name, tree) in &self.trees {
            if tree.is_empty() {
                continue;
            }
            write!(file, "T {}", format_token(name))?;
            for v in tree.to_bfs_vec() {
                write!(file, " {v}")?;
            }
            writeln!(file)?;
        }

        Ok(())
    }

    pub fn execute_query(&mut self, query: &str, modified: &mut bool) -> bool {
        let tokens = tokenize(query);
        if tokens.is_empty() {
            return true;
        }
        let cmd = tokens[0].to_uppercase();
        if cmd == "PRINT" {
            return self.exec_print(&tokens);
        }
        match cmd.chars().next() {
            Some('M') => self.exec_array(&cmd, &tokens, modified),
            Some('F') => self.exec_slist(&cmd, &tokens, modified),
            Some('L') => self.exec_dlist(&cmd, &tokens, modified),
            Some('S') => self.exec_stack(&cmd, &tokens, modified),
            Some('Q') => self.exec_queue(&cmd, &tokens, modified),
            Some('H') => self.exec_hash(&cmd, &tokens, modified),
            Some('T') => self.exec_tree(&cmd, &tokens, modified),
            _ if cmd == "ISMEMBER" => self.exec_tree(&cmd, &tokens, modified),
            _ => {
                eprintln!("Unknown command: {}", tokens[0]);
                false
            }
        }
    }

    fn exec_print(&self, tokens: &[String]) -> bool {
        if tokens.len() < 2 {
            return false;
        }
        let name = &tokens[1];
        if let Some(tree) = self.trees.get(name) {
            println!("Tree [{name}]:");
            tree.print_tree();
            return true;
        }
        if let Some(arr) = self.arrays.get(name) {
            print!("Array [{name}]: ");
            arr.print();
            return true;
        }
        if let Some(list) = self.single_lists.get(name) {
            println!("SinglyLinkedList [{name}]:");
            list.print();
            return true;
        }
        if let Some(list) = self.double_lists.get(name) {
            println!("DoublyLinkedList [{name}]:");
            list.print();
            return true;
        }
        if let Some(st) = self.stacks.get(name) {
            println!("Stack [{name}]:");
            st.print();
            return true;
        }
        if let Some(q) = self.queues.get(name) {
            println!("Queue [{name}]:");
            q.print();
            return true;
        }
        if let Some(ht) = self.hash_tables.get(name) {
            println!("HashTable [{name}]:");
            ht.print();
            return true;
        }
        println!("Structure '{name}' not found");
        false
    }

    fn exec_array(&mut self, cmd: &str, tokens: &[String], modified: &mut bool) -> bool {
        match cmd {
            "MPUSH_BACK" | "MPUSH" if tokens.len() >= 3 => {
                let val = Value::parse(&tokens[2]);
                self.arrays
                    .entry(tokens[1].clone())
                    .or_default()
                    .push_back(val.clone());
                *modified = true;
                println!("-> {val}");
                true
            }
            "MINSERT" if tokens.len() >= 4 => {
                let Ok(idx) = tokens[2].parse::<usize>() else {
                    return false;
                };
                let val = Value::parse(&tokens[3]);
                let arr = self.arrays.entry(tokens[1].clone()).or_default();
                if arr.insert(idx, val.clone()).is_ok() {
                    *modified = true;
                    println!("-> {val}");
                    true
                } else {
                    false
                }
            }
            "MGET" if tokens.len() >= 3 => {
                let Ok(idx) = tokens[2].parse::<usize>() else {
                    return false;
                };
                if let Some(val) = self.arrays.get(&tokens[1]).and_then(|a| a.get(idx)) {
                    println!("-> {val}");
                    true
                } else {
                    false
                }
            }
            "MDEL" if tokens.len() >= 3 => {
                let Ok(idx) = tokens[2].parse::<usize>() else {
                    return false;
                };
                if let Some(arr) = self.arrays.get_mut(&tokens[1]) {
                    if arr.erase(idx).is_ok() {
                        *modified = true;
                        println!("-> OK");
                        return true;
                    }
                }
                false
            }
            "MSET" if tokens.len() >= 4 => {
                let Ok(idx) = tokens[2].parse::<usize>() else {
                    return false;
                };
                let val = Value::parse(&tokens[3]);
                if let Some(arr) = self.arrays.get_mut(&tokens[1]) {
                    if arr.set(idx, val.clone()).is_ok() {
                        *modified = true;
                        println!("-> {val}");
                        return true;
                    }
                }
                false
            }
            "MLEN" | "MSIZE" if tokens.len() >= 2 => {
                let len = self.arrays.get(&tokens[1]).map_or(0, Array::len);
                println!("-> {len}");
                true
            }
            "MPRINT" if tokens.len() >= 2 => {
                if let Some(arr) = self.arrays.get(&tokens[1]) {
                    arr.print();
                }
                true
            }
            _ => false,
        }
    }

    fn exec_slist(&mut self, cmd: &str, tokens: &[String], modified: &mut bool) -> bool {
        match cmd {
            "FPUSH_BACK" | "FPUSH" if tokens.len() >= 3 => {
                let val = Value::parse(&tokens[2]);
                self.single_lists
                    .entry(tokens[1].clone())
                    .or_default()
                    .push_back(val.clone());
                *modified = true;
                println!("-> {val}");
                true
            }
            "FPUSH_FRONT" if tokens.len() >= 3 => {
                let val = Value::parse(&tokens[2]);
                self.single_lists
                    .entry(tokens[1].clone())
                    .or_default()
                    .push_front(val.clone());
                *modified = true;
                println!("-> {val}");
                true
            }
            "FINSERT_BEFORE" if tokens.len() >= 4 => {
                let target = Value::parse(&tokens[2]);
                let val = Value::parse(&tokens[3]);
                let list = self.single_lists.entry(tokens[1].clone()).or_default();
                if list.insert_before(&target, val.clone()) {
                    *modified = true;
                }
                println!("-> {val}");
                true
            }
            "FINSERT_AFTER" if tokens.len() >= 4 => {
                let target = Value::parse(&tokens[2]);
                let val = Value::parse(&tokens[3]);
                let list = self.single_lists.entry(tokens[1].clone()).or_default();
                if list.insert_after(&target, val.clone()) {
                    *modified = true;
                }
                println!("-> {val}");
                true
            }
            "FPOP_FRONT" if tokens.len() >= 2 => {
                if let Some(list) = self.single_lists.get_mut(&tokens[1]) {
                    list.pop_front();
                    *modified = true;
                    println!("-> OK");
                    return true;
                }
                false
            }
            "FPOP_BACK" if tokens.len() >= 2 => {
                if let Some(list) = self.single_lists.get_mut(&tokens[1]) {
                    list.pop_back();
                    *modified = true;
                    println!("-> OK");
                    return true;
                }
                false
            }
            "FDEL" | "FDEL_VAL" if tokens.len() >= 3 => {
                if let Some(list) = self.single_lists.get_mut(&tokens[1]) {
                    list.remove_by_value(&Value::parse(&tokens[2]));
                    *modified = true;
                    println!("-> OK");
                    return true;
                }
                false
            }
            "FDEL_BEFORE" if tokens.len() >= 3 => {
                if let Some(list) = self.single_lists.get_mut(&tokens[1]) {
                    list.remove_before(&Value::parse(&tokens[2]));
                    *modified = true;
                    println!("-> OK");
                    return true;
                }
                false
            }
            "FDEL_AFTER" if tokens.len() >= 3 => {
                if let Some(list) = self.single_lists.get_mut(&tokens[1]) {
                    list.remove_after(&Value::parse(&tokens[2]));
                    *modified = true;
                    println!("-> OK");
                    return true;
                }
                false
            }
            "FGET" if tokens.len() >= 3 => {
                let Ok(idx) = tokens[2].parse::<usize>() else {
                    return false;
                };
                if let Some(val) = self
                    .single_lists
                    .get(&tokens[1])
                    .and_then(|l| l.get_at(idx))
                {
                    println!("-> {val}");
                    return true;
                }
                false
            }
            "FSEARCH" if tokens.len() >= 3 => {
                let val = Value::parse(&tokens[2]);
                if let Some(list) = self.single_lists.get(&tokens[1]) {
                    if let Some(idx) = list.search_by_value(&val) {
                        println!("Value {val} found at index: {idx}");
                    } else {
                        println!("Value {val} not found in the list.");
                    }
                    return true;
                }
                false
            }
            "FLEN" | "FSIZE" if tokens.len() >= 2 => {
                let len = self
                    .single_lists
                    .get(&tokens[1])
                    .map_or(0, OneLinkedList::len);
                println!("-> {len}");
                true
            }
            "FPRINT" if tokens.len() >= 2 => {
                if let Some(list) = self.single_lists.get(&tokens[1]) {
                    list.print();
                }
                true
            }
            "FPRINT_REV" if tokens.len() >= 2 => {
                if let Some(list) = self.single_lists.get(&tokens[1]) {
                    list.print_reverse();
                }
                true
            }
            "FPRINT_ASC" | "FPRINT_DESC" if tokens.len() >= 2 => {
                if let Some(list) = self.single_lists.get(&tokens[1]) {
                    let mut vals = list.to_vec();
                    vals.sort_by(|a, b| {
                        if cmd == "FPRINT_ASC" {
                            a.partial_cmp(b).unwrap_or(std::cmp::Ordering::Equal)
                        } else {
                            b.partial_cmp(a).unwrap_or(std::cmp::Ordering::Equal)
                        }
                    });
                    for (i, v) in vals.iter().enumerate() {
                        println!("{i} : {v}");
                    }
                }
                true
            }
            _ => false,
        }
    }

    fn exec_dlist(&mut self, cmd: &str, tokens: &[String], modified: &mut bool) -> bool {
        match cmd {
            "LPUSH_BACK" | "LPUSH" if tokens.len() >= 3 => {
                let val = Value::parse(&tokens[2]);
                self.double_lists
                    .entry(tokens[1].clone())
                    .or_default()
                    .push_back(val.clone());
                *modified = true;
                println!("-> {val}");
                true
            }
            "LPUSH_FRONT" if tokens.len() >= 3 => {
                let val = Value::parse(&tokens[2]);
                self.double_lists
                    .entry(tokens[1].clone())
                    .or_default()
                    .push_front(val.clone());
                *modified = true;
                println!("-> {val}");
                true
            }
            "LINSERT_BEFORE" if tokens.len() >= 4 => {
                let target = Value::parse(&tokens[2]);
                let val = Value::parse(&tokens[3]);
                let list = self.double_lists.entry(tokens[1].clone()).or_default();
                if list.insert_before(&target, val.clone()) {
                    *modified = true;
                }
                println!("-> {val}");
                true
            }
            "LINSERT_AFTER" if tokens.len() >= 4 => {
                let target = Value::parse(&tokens[2]);
                let val = Value::parse(&tokens[3]);
                let list = self.double_lists.entry(tokens[1].clone()).or_default();
                if list.insert_after(&target, val.clone()) {
                    *modified = true;
                }
                println!("-> {val}");
                true
            }
            "LPOP_FRONT" if tokens.len() >= 2 => {
                if let Some(list) = self.double_lists.get_mut(&tokens[1]) {
                    list.pop_front();
                    *modified = true;
                    println!("-> OK");
                    return true;
                }
                false
            }
            "LPOP_BACK" if tokens.len() >= 2 => {
                if let Some(list) = self.double_lists.get_mut(&tokens[1]) {
                    list.pop_back();
                    *modified = true;
                    println!("-> OK");
                    return true;
                }
                false
            }
            "LDEL" | "LDEL_VAL" if tokens.len() >= 3 => {
                if let Some(list) = self.double_lists.get_mut(&tokens[1]) {
                    list.remove_by_value(&Value::parse(&tokens[2]));
                    *modified = true;
                    println!("-> OK");
                    return true;
                }
                false
            }
            "LDEL_BEFORE" if tokens.len() >= 3 => {
                if let Some(list) = self.double_lists.get_mut(&tokens[1]) {
                    list.remove_before(&Value::parse(&tokens[2]));
                    *modified = true;
                    println!("-> OK");
                    return true;
                }
                false
            }
            "LDEL_AFTER" if tokens.len() >= 3 => {
                if let Some(list) = self.double_lists.get_mut(&tokens[1]) {
                    list.remove_after(&Value::parse(&tokens[2]));
                    *modified = true;
                    println!("-> OK");
                    return true;
                }
                false
            }
            "LGET" if tokens.len() >= 3 => {
                let Ok(idx) = tokens[2].parse::<usize>() else {
                    return false;
                };
                if let Some(val) = self
                    .double_lists
                    .get(&tokens[1])
                    .and_then(|l| l.get_at(idx))
                {
                    println!("-> {val}");
                    return true;
                }
                false
            }
            "LSEARCH" if tokens.len() >= 3 => {
                let val = Value::parse(&tokens[2]);
                if let Some(list) = self.double_lists.get(&tokens[1]) {
                    if let Some(idx) = list.search_by_value(&val) {
                        println!("Value {val} found at index: {idx}");
                    } else {
                        println!("Value {val} not found in the list.");
                    }
                    return true;
                }
                false
            }
            "LLEN" | "LSIZE" if tokens.len() >= 2 => {
                let len = self
                    .double_lists
                    .get(&tokens[1])
                    .map_or(0, DoublyLinkedList::len);
                println!("-> {len}");
                true
            }
            "LPRINT" if tokens.len() >= 2 => {
                if let Some(list) = self.double_lists.get(&tokens[1]) {
                    list.print();
                }
                true
            }
            "LPRINT_REV" if tokens.len() >= 2 => {
                if let Some(list) = self.double_lists.get(&tokens[1]) {
                    list.print_reverse();
                }
                true
            }
            "LPRINT_ASC" | "LPRINT_DESC" if tokens.len() >= 2 => {
                if let Some(list) = self.double_lists.get(&tokens[1]) {
                    let mut vals = list.to_vec();
                    vals.sort_by(|a, b| {
                        if cmd == "LPRINT_ASC" {
                            a.partial_cmp(b).unwrap_or(std::cmp::Ordering::Equal)
                        } else {
                            b.partial_cmp(a).unwrap_or(std::cmp::Ordering::Equal)
                        }
                    });
                    for (i, v) in vals.iter().enumerate() {
                        println!("{i} : {v}");
                    }
                }
                true
            }
            _ => false,
        }
    }

    fn exec_stack(&mut self, cmd: &str, tokens: &[String], modified: &mut bool) -> bool {
        match cmd {
            "SPUSH" if tokens.len() >= 3 => {
                let val = Value::parse(&tokens[2]);
                self.stacks
                    .entry(tokens[1].clone())
                    .or_default()
                    .push(val.clone());
                *modified = true;
                println!("-> {val}");
                true
            }
            "SPOP" if tokens.len() >= 2 => {
                if let Some(val) = self.stacks.get_mut(&tokens[1]).and_then(Stack::pop) {
                    *modified = true;
                    println!("-> {val}");
                    true
                } else {
                    println!("Stack is empty");
                    false
                }
            }
            "STOP" | "SGET" if tokens.len() >= 2 => {
                if let Some(val) = self.stacks.get(&tokens[1]).and_then(Stack::top) {
                    println!("-> {val}");
                    true
                } else {
                    println!("Stack is empty");
                    false
                }
            }
            "SSIZE" if tokens.len() >= 2 => {
                let sz = self.stacks.get(&tokens[1]).map_or(0, Stack::size);
                println!("-> {sz}");
                true
            }
            "SPRINT" if tokens.len() >= 2 => {
                if let Some(st) = self.stacks.get(&tokens[1]) {
                    st.print();
                } else {
                    println!("Stack is empty");
                }
                true
            }
            _ => false,
        }
    }

    fn exec_queue(&mut self, cmd: &str, tokens: &[String], modified: &mut bool) -> bool {
        match cmd {
            "QPUSH" if tokens.len() >= 3 => {
                let val = Value::parse(&tokens[2]);
                self.queues
                    .entry(tokens[1].clone())
                    .or_default()
                    .push(val.clone());
                *modified = true;
                println!("-> {val}");
                true
            }
            "QPOP" if tokens.len() >= 2 => {
                if let Some(val) = self.queues.get_mut(&tokens[1]).and_then(Queue::pop) {
                    *modified = true;
                    println!("-> {val}");
                    true
                } else {
                    println!("Queue is empty");
                    false
                }
            }
            "QFRONT" | "QGET" if tokens.len() >= 2 => {
                if let Some(val) = self.queues.get(&tokens[1]).and_then(Queue::front) {
                    println!("-> {val}");
                    true
                } else {
                    println!("Queue is empty");
                    false
                }
            }
            "QSIZE" if tokens.len() >= 2 => {
                let sz = self.queues.get(&tokens[1]).map_or(0, Queue::size);
                println!("-> {sz}");
                true
            }
            "QPRINT" if tokens.len() >= 2 => {
                if let Some(q) = self.queues.get(&tokens[1]) {
                    q.print();
                } else {
                    println!("Queue is empty");
                }
                true
            }
            _ => false,
        }
    }

    fn exec_hash(&mut self, cmd: &str, tokens: &[String], modified: &mut bool) -> bool {
        match cmd {
            "HSET" | "HINSERT" if tokens.len() >= 4 => {
                let val = Value::parse(&tokens[3]);
                self.hash_tables
                    .entry(tokens[1].clone())
                    .or_default()
                    .insert(tokens[2].clone(), val.clone());
                *modified = true;
                println!("-> {val}");
                true
            }
            "HGET" if tokens.len() >= 3 => {
                if let Some(val) = self
                    .hash_tables
                    .get(&tokens[1])
                    .and_then(|ht| ht.get(&tokens[2]))
                {
                    println!("-> {val}");
                    true
                } else {
                    println!("-> NOT_FOUND");
                    false
                }
            }
            "HDEL" if tokens.len() >= 3 => {
                if let Some(ht) = self.hash_tables.get_mut(&tokens[1]) {
                    if ht.remove(&tokens[2]) {
                        *modified = true;
                        println!("-> OK");
                        return true;
                    }
                }
                println!("-> NOT_FOUND");
                false
            }
            "HCONTAINS" if tokens.len() >= 3 => {
                let found = self
                    .hash_tables
                    .get(&tokens[1])
                    .is_some_and(|ht| ht.contains(&tokens[2]));
                println!("{}", if found { "-> TRUE" } else { "-> FALSE" });
                true
            }
            "HSIZE" if tokens.len() >= 2 => {
                let sz = self.hash_tables.get(&tokens[1]).map_or(0, HashTable::size);
                println!("-> {sz}");
                true
            }
            "HPRINT" if tokens.len() >= 2 => {
                if let Some(ht) = self.hash_tables.get(&tokens[1]) {
                    ht.print();
                } else {
                    println!("{{}}");
                }
                true
            }
            _ => false,
        }
    }

    fn exec_tree(&mut self, cmd: &str, tokens: &[String], modified: &mut bool) -> bool {
        match cmd {
            "TINSERT" if tokens.len() >= 3 => {
                let Some(val) = Value::parse_f64_strict(&tokens[2]) else {
                    eprintln!("Error: tree supports only numbers");
                    return false;
                };
                self.trees.entry(tokens[1].clone()).or_default().insert(val);
                *modified = true;
                println!("-> {val}");
                true
            }
            "TSEARCH" | "ISMEMBER" if tokens.len() >= 3 => {
                let found = Value::parse_f64_strict(&tokens[2])
                    .is_some_and(|v| self.trees.get(&tokens[1]).is_some_and(|t| t.search(v)));
                println!("{}", if found { "-> TRUE" } else { "-> FALSE" });
                true
            }
            "TISCOMPLETE" | "TCHECK" if tokens.len() >= 2 => {
                let ok = self
                    .trees
                    .get(&tokens[1])
                    .is_none_or(CompleteBinaryTree::is_complete);
                println!("{}", if ok { "-> TRUE" } else { "-> FALSE" });
                true
            }
            "TDEL" if tokens.len() >= 2 => {
                let Some(tree) = self.trees.get_mut(&tokens[1]) else {
                    println!("Tree not found");
                    return false;
                };
                if tokens.len() == 2 {
                    println!(
                        "{}",
                        if tree.is_complete() {
                            "-> TRUE"
                        } else {
                            "-> FALSE"
                        }
                    );
                    return true;
                }
                let Some(val) = Value::parse_f64_strict(&tokens[2]) else {
                    eprintln!("Error: tree supports only numbers");
                    return false;
                };
                if tree.remove(val) {
                    *modified = true;
                    println!("-> OK");
                    true
                } else {
                    println!("-> NOT_FOUND");
                    false
                }
            }
            "TGET" if tokens.len() >= 2 => {
                let Some(tree) = self.trees.get(&tokens[1]) else {
                    println!("(empty tree)");
                    return true;
                };
                let order = tokens
                    .get(2)
                    .map_or("INORDER", String::as_str)
                    .to_uppercase();
                match order.as_str() {
                    "PREORDER" | "PRE" => tree.print_preorder(),
                    "POSTORDER" | "POST" => tree.print_postorder(),
                    "BFS" | "LEVEL" => tree.print_bfs(),
                    _ => tree.print_inorder(),
                }
                true
            }
            "TPRINT" if tokens.len() >= 2 => {
                if let Some(tree) = self.trees.get(&tokens[1]) {
                    tree.print_tree();
                } else {
                    println!("(empty tree)");
                }
                true
            }
            "TSIZE" if tokens.len() >= 2 => {
                let sz = self
                    .trees
                    .get(&tokens[1])
                    .map_or(0, CompleteBinaryTree::size);
                println!("-> {sz}");
                true
            }
            "TSUCC" | "TPRED" if tokens.len() >= 3 => {
                let Some(val) = Value::parse_f64_strict(&tokens[2]) else {
                    return false;
                };
                if let Some(tree) = self.trees.get(&tokens[1]) {
                    let res = if cmd == "TSUCC" {
                        tree.find_successor(val)
                    } else {
                        tree.find_predecessor(val)
                    };
                    if let Some(out) = res {
                        println!("-> {out}");
                        return true;
                    }
                }
                println!(
                    "{}",
                    if cmd == "TSUCC" {
                        "No successor found"
                    } else {
                        "No predecessor found"
                    }
                );
                false
            }
            _ => false,
        }
    }
}
