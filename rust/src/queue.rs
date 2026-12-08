use crate::io_util::{read_binary_items, read_text_items, write_binary_items, write_text_items};
use std::collections::VecDeque;

#[derive(Debug, Clone)]
pub struct MyQueue {
    data: VecDeque<String>,
}

impl MyQueue {
    pub fn new() -> Self {
        Self {
            data: VecDeque::new(),
        }
    }

    pub fn create(&mut self) {
        self.data.clear();
    }

    pub fn push(&mut self, val: String) {
        self.data.push_back(val);
    }

    pub fn pop(&mut self) -> String {
        self.data
            .pop_front()
            .unwrap_or_else(|| String::from("EMPTY"))
    }

    pub fn peek(&self) -> String {
        self.data
            .front()
            .cloned()
            .unwrap_or_else(|| String::from("EMPTY"))
    }

    pub fn empty(&self) -> bool {
        self.data.is_empty()
    }

    pub fn get_size(&self) -> usize {
        self.data.len()
    }

    pub fn print(&self) {
        if self.data.is_empty() {
            println!("[EMPTY QUEUE]");
            return;
        }
        print!("front -> [ ");
        for item in &self.data {
            print!("{item} ");
        }
        println!("]");
    }

    pub fn swap(&mut self, other: &mut Self) {
        std::mem::swap(&mut self.data, &mut other.data);
    }

    pub fn save_to_file(&self, file_name: &str) -> bool {
        write_text_items(file_name, "Q", self.data.iter().map(String::as_str))
    }

    pub fn load_from_file(&mut self, file_name: &str) -> bool {
        let Some(items) = read_text_items(file_name, "Q") else {
            return false;
        };
        self.data = items.into_iter().collect();
        true
    }

    pub fn save_binary(&self, file_name: &str) -> bool {
        write_binary_items(file_name, b'Q', self.data.iter().map(String::as_str))
    }

    pub fn load_binary(&mut self, file_name: &str) -> bool {
        let Some(items) = read_binary_items(file_name, b'Q') else {
            return false;
        };
        self.data = items.into_iter().collect();
        true
    }
}

impl Default for MyQueue {
    fn default() -> Self {
        Self::new()
    }
}
