use crate::io_util::{read_binary_items, read_text_items, write_binary_items, write_text_items};
use std::collections::VecDeque;

#[derive(Debug, Clone)]
struct Node {
    value: String,
    left: Option<Box<Node>>,
    right: Option<Box<Node>>,
}

impl Node {
    fn new(value: String) -> Self {
        Self {
            value,
            left: None,
            right: None,
        }
    }
}

#[derive(Debug, Clone)]
pub struct CompleteBinaryTree {
    root: Option<Box<Node>>,
    node_count: usize,
}

impl CompleteBinaryTree {
    pub fn new() -> Self {
        Self {
            root: None,
            node_count: 0,
        }
    }

    pub fn create(&mut self) {
        self.root = None;
        self.node_count = 0;
    }

    pub fn insert(&mut self, value: String) {
        let new_node = Box::new(Node::new(value));
        if self.node_count == 0 {
            self.root = Some(new_node);
            self.node_count = 1;
            return;
        }
        let target_idx = self.node_count + 1;
        let bits = usize::BITS - target_idx.leading_zeros();
        let mut cur = self.root.as_deref_mut().expect("root exists");
        for shift in (1..(bits - 1)).rev() {
            let go_right = ((target_idx >> shift) & 1) == 1;
            cur = if go_right {
                cur.right.as_deref_mut().expect("right path exists")
            } else {
                cur.left.as_deref_mut().expect("left path exists")
            };
        }
        if (target_idx & 1) == 0 {
            cur.left = Some(new_node);
        } else {
            cur.right = Some(new_node);
        }
        self.node_count += 1;
    }

    pub fn find(&self, value: &str) -> bool {
        self.find_bfs_position(value).is_some()
    }

    pub fn remove(&mut self, value: &str) -> bool {
        let Some(target_pos) = self.find_bfs_position(value) else {
            return false;
        };
        if self.node_count == 1 {
            self.root = None;
            self.node_count = 0;
            return true;
        }
        let last_pos = self.node_count;
        let last_val = self.take_node_value_at(last_pos);
        self.node_count -= 1;
        if target_pos < last_pos {
            self.set_node_value_at(target_pos, last_val);
        }
        true
    }

    pub fn is_complete(&self) -> bool {
        let Some(root) = self.root.as_deref() else {
            return true;
        };
        let mut q = VecDeque::new();
        q.push_back(root);
        let mut seen_null = false;
        while let Some(node) = q.pop_front() {
            if let Some(left) = node.left.as_deref() {
                if seen_null {
                    return false;
                }
                q.push_back(left);
            } else {
                seen_null = true;
            }
            if let Some(right) = node.right.as_deref() {
                if seen_null {
                    return false;
                }
                q.push_back(right);
            } else {
                seen_null = true;
            }
        }
        true
    }

    pub fn find_successor(&self, value: &str) -> String {
        let mut order = Vec::with_capacity(self.node_count);
        Self::collect_in_order(self.root.as_deref(), &mut order);
        for i in 0..order.len().saturating_sub(1) {
            if order[i] == value {
                return order[i + 1].to_string();
            }
        }
        String::from("NOT_FOUND")
    }

    pub fn find_predecessor(&self, value: &str) -> String {
        let mut order = Vec::with_capacity(self.node_count);
        Self::collect_in_order(self.root.as_deref(), &mut order);
        for i in 1..order.len() {
            if order[i] == value {
                return order[i - 1].to_string();
            }
        }
        String::from("NOT_FOUND")
    }

    pub fn get_size(&self) -> usize {
        self.node_count
    }

    pub fn print_pre_order(&self) {
        Self::print_pre_helper(self.root.as_deref());
        println!();
    }

    pub fn print_in_order(&self) {
        Self::print_in_helper(self.root.as_deref());
        println!();
    }

    pub fn print_post_order(&self) {
        Self::print_post_helper(self.root.as_deref());
        println!();
    }

    pub fn print_bfs(&self) {
        let items = self.collect_bfs_refs();
        if items.is_empty() {
            println!("[EMPTY TREE]");
            return;
        }
        for item in items {
            print!("{item} ");
        }
        println!();
    }

    pub fn print_tree(&self) {
        if self.root.is_none() {
            println!("[EMPTY TREE]");
            return;
        }
        Self::print_tree_helper(self.root.as_deref(), 0);
    }

    pub fn swap(&mut self, other: &mut Self) {
        std::mem::swap(&mut self.root, &mut other.root);
        std::mem::swap(&mut self.node_count, &mut other.node_count);
    }

    pub fn save_to_file(&self, file_name: &str) -> bool {
        write_text_items(file_name, "T", self.collect_bfs_refs())
    }

    pub fn load_from_file(&mut self, file_name: &str) -> bool {
        let Some(items) = read_text_items(file_name, "T") else {
            return false;
        };
        let mut loaded = Self::new();
        for item in items {
            loaded.insert(item);
        }
        self.swap(&mut loaded);
        true
    }

    pub fn save_binary(&self, file_name: &str) -> bool {
        write_binary_items(file_name, b'T', self.collect_bfs_refs())
    }

    pub fn load_binary(&mut self, file_name: &str) -> bool {
        let Some(items) = read_binary_items(file_name, b'T') else {
            return false;
        };
        let mut loaded = Self::new();
        for item in items {
            loaded.insert(item);
        }
        self.swap(&mut loaded);
        true
    }

    fn find_bfs_position(&self, value: &str) -> Option<usize> {
        let root = self.root.as_deref()?;
        let mut q = VecDeque::new();
        q.push_back(root);
        let mut pos = 1;
        while let Some(node) = q.pop_front() {
            if node.value == value {
                return Some(pos);
            }
            if let Some(left) = node.left.as_deref() {
                q.push_back(left);
            }
            if let Some(right) = node.right.as_deref() {
                q.push_back(right);
            }
            pos += 1;
        }
        None
    }

    fn take_node_value_at(&mut self, idx: usize) -> String {
        let bits = usize::BITS - idx.leading_zeros();
        let mut cur = self.root.as_deref_mut().expect("root exists");
        for shift in (1..(bits - 1)).rev() {
            let go_right = ((idx >> shift) & 1) == 1;
            cur = if go_right {
                cur.right.as_deref_mut().expect("right exists")
            } else {
                cur.left.as_deref_mut().expect("left exists")
            };
        }
        let child = if (idx & 1) == 0 {
            cur.left.take().expect("left leaf exists")
        } else {
            cur.right.take().expect("right leaf exists")
        };
        child.value
    }

    fn set_node_value_at(&mut self, idx: usize, val: String) {
        let bits = usize::BITS - idx.leading_zeros();
        let mut cur = self.root.as_deref_mut().expect("root exists");
        for shift in (0..(bits - 1)).rev() {
            let go_right = ((idx >> shift) & 1) == 1;
            cur = if go_right {
                cur.right.as_deref_mut().expect("right exists")
            } else {
                cur.left.as_deref_mut().expect("left exists")
            };
        }
        cur.value = val;
    }

    fn collect_bfs_refs(&self) -> Vec<&str> {
        let mut items = Vec::with_capacity(self.node_count);
        let Some(root) = self.root.as_deref() else {
            return items;
        };
        let mut q = VecDeque::new();
        q.push_back(root);
        while let Some(node) = q.pop_front() {
            items.push(node.value.as_str());
            if let Some(left) = node.left.as_deref() {
                q.push_back(left);
            }
            if let Some(right) = node.right.as_deref() {
                q.push_back(right);
            }
        }
        items
    }

    fn collect_in_order<'a>(node: Option<&'a Node>, out: &mut Vec<&'a str>) {
        let Some(n) = node else {
            return;
        };
        Self::collect_in_order(n.left.as_deref(), out);
        out.push(n.value.as_str());
        Self::collect_in_order(n.right.as_deref(), out);
    }

    fn print_pre_helper(node: Option<&Node>) {
        let Some(n) = node else {
            return;
        };
        print!("{} ", n.value);
        Self::print_pre_helper(n.left.as_deref());
        Self::print_pre_helper(n.right.as_deref());
    }

    fn print_in_helper(node: Option<&Node>) {
        let Some(n) = node else {
            return;
        };
        Self::print_in_helper(n.left.as_deref());
        print!("{} ", n.value);
        Self::print_in_helper(n.right.as_deref());
    }

    fn print_post_helper(node: Option<&Node>) {
        let Some(n) = node else {
            return;
        };
        Self::print_post_helper(n.left.as_deref());
        Self::print_post_helper(n.right.as_deref());
        print!("{} ", n.value);
    }

    fn print_tree_helper(node: Option<&Node>, depth: usize) {
        let Some(n) = node else {
            return;
        };
        Self::print_tree_helper(n.right.as_deref(), depth + 1);
        println!("{}{}", "    ".repeat(depth), n.value);
        Self::print_tree_helper(n.left.as_deref(), depth + 1);
    }
}

impl Default for CompleteBinaryTree {
    fn default() -> Self {
        Self::new()
    }
}
