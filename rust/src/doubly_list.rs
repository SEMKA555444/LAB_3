use crate::io_util::{read_binary_items, read_text_items, write_binary_items, write_text_items};
use std::collections::LinkedList;

#[derive(Debug, Clone)]
pub struct DoubleList {
    data: LinkedList<String>,
}

impl DoubleList {
    pub fn new() -> Self {
        Self {
            data: LinkedList::new(),
        }
    }

    pub fn create(&mut self) {
        self.data.clear();
    }

    pub fn push_front(&mut self, val: String) {
        self.data.push_front(val);
    }

    pub fn push_back(&mut self, val: String) {
        self.data.push_back(val);
    }

    pub fn pop_front(&mut self) {
        self.data.pop_front();
    }

    pub fn pop_back(&mut self) {
        self.data.pop_back();
    }

    pub fn insert_after(&mut self, target: &str, val: String) {
        let mut rebuilt = LinkedList::new();
        let mut inserted = false;
        while let Some(item) = self.data.pop_front() {
            let matched = !inserted && item == target;
            rebuilt.push_back(item);
            if matched {
                rebuilt.push_back(val.clone());
                inserted = true;
            }
        }
        self.data = rebuilt;
    }

    pub fn insert_before(&mut self, target: &str, val: String) {
        let mut rebuilt = LinkedList::new();
        let mut inserted = false;
        while let Some(item) = self.data.pop_front() {
            if !inserted && item == target {
                rebuilt.push_back(val.clone());
                inserted = true;
            }
            rebuilt.push_back(item);
        }
        self.data = rebuilt;
    }

    pub fn remove(&mut self, target: &str) {
        let mut rebuilt = LinkedList::new();
        let mut removed = false;
        while let Some(item) = self.data.pop_front() {
            if !removed && item == target {
                removed = true;
                continue;
            }
            rebuilt.push_back(item);
        }
        self.data = rebuilt;
    }

    pub fn remove_after(&mut self, target: &str) {
        let mut rebuilt = LinkedList::new();
        let mut drop_next = false;
        let mut done = false;
        while let Some(item) = self.data.pop_front() {
            if drop_next {
                drop_next = false;
                continue;
            }
            if !done && item == target {
                drop_next = true;
                done = true;
            }
            rebuilt.push_back(item);
        }
        self.data = rebuilt;
    }

    pub fn remove_before(&mut self, target: &str) {
        let mut rebuilt = LinkedList::new();
        let mut done = false;
        while let Some(item) = self.data.pop_front() {
            if !done && item == target && !rebuilt.is_empty() {
                rebuilt.pop_back();
                done = true;
            }
            rebuilt.push_back(item);
        }
        self.data = rebuilt;
    }

    pub fn find(&self, target: &str) -> bool {
        self.data.iter().any(|x| x == target)
    }

    pub fn get_first(&self) -> String {
        self.data
            .front()
            .cloned()
            .unwrap_or_else(|| String::from("EMPTY"))
    }

    pub fn get_last(&self) -> String {
        self.data
            .back()
            .cloned()
            .unwrap_or_else(|| String::from("EMPTY"))
    }

    pub fn print(&self) {
        if self.data.is_empty() {
            println!("-> EMPTY");
            return;
        }
        print!("-> ");
        for item in &self.data {
            print!("{item} ");
        }
        println!();
    }

    pub fn swap(&mut self, other: &mut Self) {
        std::mem::swap(&mut self.data, &mut other.data);
    }

    pub fn save_to_file(&self, file_name: &str) -> bool {
        write_text_items(file_name, "D", self.data.iter().map(String::as_str))
    }

    pub fn load_from_file(&mut self, file_name: &str) -> bool {
        let Some(items) = read_text_items(file_name, "D") else {
            return false;
        };
        self.data = items.into_iter().collect();
        true
    }

    pub fn save_binary(&self, file_name: &str) -> bool {
        write_binary_items(file_name, b'D', self.data.iter().map(String::as_str))
    }

    pub fn load_binary(&mut self, file_name: &str) -> bool {
        let Some(items) = read_binary_items(file_name, b'D') else {
            return false;
        };
        self.data = items.into_iter().collect();
        true
    }
}

impl Default for DoubleList {
    fn default() -> Self {
        Self::new()
    }
}
