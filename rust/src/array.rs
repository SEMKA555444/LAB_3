use crate::io_util::{read_binary_items, read_text_items, write_binary_items, write_text_items};

#[derive(Debug, Clone)]
pub struct MyArray {
    data: Vec<String>,
}

impl MyArray {
    pub fn new() -> Self {
        Self { data: Vec::new() }
    }

    pub fn create(&mut self) {
        self.data.clear();
    }

    pub fn push_back(&mut self, value: String) {
        self.data.push(value);
    }

    pub fn insert_at(&mut self, index: usize, value: String) {
        if index <= self.data.len() {
            self.data.insert(index, value);
        }
    }

    pub fn remove_at(&mut self, index: usize) {
        if index < self.data.len() {
            self.data.remove(index);
        }
    }

    pub fn get(&self, index: usize) -> String {
        self.data
            .get(index)
            .cloned()
            .unwrap_or_else(|| String::from("ERROR: Index out of bounds"))
    }

    pub fn set(&mut self, index: usize, value: String) {
        if let Some(slot) = self.data.get_mut(index) {
            *slot = value;
        }
    }

    pub fn length(&self) -> usize {
        self.data.len()
    }

    pub fn print(&self) {
        if self.data.is_empty() {
            println!("[EMPTY]");
            return;
        }
        print!("[ ");
        for item in &self.data {
            print!("{item} ");
        }
        println!("]");
    }

    pub fn swap(&mut self, other: &mut Self) {
        std::mem::swap(&mut self.data, &mut other.data);
    }

    pub fn save_to_file(&self, file_name: &str) -> bool {
        write_text_items(file_name, "A", self.data.iter().map(String::as_str))
    }

    pub fn load_from_file(&mut self, file_name: &str) -> bool {
        let Some(items) = read_text_items(file_name, "A") else {
            return false;
        };
        self.data = items;
        true
    }

    pub fn save_binary(&self, file_name: &str) -> bool {
        write_binary_items(file_name, b'A', self.data.iter().map(String::as_str))
    }

    pub fn load_binary(&mut self, file_name: &str) -> bool {
        let Some(items) = read_binary_items(file_name, b'A') else {
            return false;
        };
        self.data = items;
        true
    }
}

impl Default for MyArray {
    fn default() -> Self {
        Self::new()
    }
}
