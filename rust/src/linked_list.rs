use crate::io_util::{read_binary_items, read_text_items, write_binary_items, write_text_items};

#[derive(Debug, Clone)]
struct Node {
    value: String,
    next: Option<Box<Node>>,
}

#[derive(Debug, Clone)]
pub struct ForwardList {
    head: Option<Box<Node>>,
}

impl ForwardList {
    pub fn new() -> Self {
        Self { head: None }
    }

    pub fn create(&mut self) {
        self.head = None;
    }

    pub fn push_front(&mut self, val: String) {
        let new_node = Box::new(Node {
            value: val,
            next: self.head.take(),
        });
        self.head = Some(new_node);
    }

    pub fn push_back(&mut self, val: String) {
        let new_node = Box::new(Node {
            value: val,
            next: None,
        });
        let mut cur = &mut self.head;
        while let Some(node) = cur {
            cur = &mut node.next;
        }
        *cur = Some(new_node);
    }

    pub fn insert_after(&mut self, target: &str, val: String) {
        let mut cur = &mut self.head;
        while let Some(node) = cur {
            if node.value == target {
                let new_node = Box::new(Node {
                    value: val,
                    next: node.next.take(),
                });
                node.next = Some(new_node);
                return;
            }
            cur = &mut node.next;
        }
    }

    pub fn insert_before(&mut self, target: &str, val: String) {
        let mut cur = &mut self.head;
        while cur.as_ref().is_some_and(|node| node.value != target) {
            cur = &mut cur.as_mut().unwrap().next;
        }
        if cur.is_some() {
            let new_node = Box::new(Node {
                value: val,
                next: cur.take(),
            });
            *cur = Some(new_node);
        }
    }

    pub fn remove(&mut self, target: &str) {
        let mut cur = &mut self.head;
        while cur.as_ref().is_some_and(|node| node.value != target) {
            cur = &mut cur.as_mut().unwrap().next;
        }
        if let Some(removed) = cur.take() {
            *cur = removed.next;
        }
    }

    pub fn pop_front(&mut self) {
        if let Some(node) = self.head.take() {
            self.head = node.next;
        }
    }

    pub fn pop_back(&mut self) {
        let mut cur = &mut self.head;
        while cur.as_ref().is_some_and(|node| node.next.is_some()) {
            cur = &mut cur.as_mut().unwrap().next;
        }
        *cur = None;
    }

    pub fn remove_after(&mut self, target: &str) {
        let mut cur = &mut self.head;
        while let Some(node) = cur {
            if node.value == target {
                if let Some(removed) = node.next.take() {
                    node.next = removed.next;
                }
                return;
            }
            cur = &mut node.next;
        }
    }

    pub fn remove_before(&mut self, target: &str) {
        let mut cur = &mut self.head;
        while cur
            .as_ref()
            .and_then(|n| n.next.as_ref())
            .is_some_and(|next_node| next_node.value != target)
        {
            cur = &mut cur.as_mut().unwrap().next;
        }
        if cur
            .as_ref()
            .and_then(|n| n.next.as_ref())
            .is_some_and(|next_node| next_node.value == target)
        {
            let removed = cur.take().unwrap();
            *cur = removed.next;
        }
    }

    pub fn find(&self, target: &str) -> bool {
        let mut cur = &self.head;
        while let Some(node) = cur {
            if node.value == target {
                return true;
            }
            cur = &node.next;
        }
        false
    }

    pub fn get_first(&self) -> String {
        self.head
            .as_ref()
            .map_or_else(|| String::from("EMPTY"), |n| n.value.clone())
    }

    pub fn get_last(&self) -> String {
        let mut cur = &self.head;
        let mut last = "EMPTY";
        while let Some(node) = cur {
            last = &node.value;
            cur = &node.next;
        }
        String::from(last)
    }

    pub fn print(&self) {
        if self.head.is_none() {
            println!("-> EMPTY");
            return;
        }
        print!("-> ");
        let mut cur = &self.head;
        while let Some(node) = cur {
            print!("{} ", node.value);
            cur = &node.next;
        }
        println!();
    }

    pub fn swap(&mut self, other: &mut Self) {
        std::mem::swap(&mut self.head, &mut other.head);
    }

    fn collect_refs(&self) -> Vec<&str> {
        let mut items = Vec::new();
        let mut cur = &self.head;
        while let Some(node) = cur {
            items.push(node.value.as_str());
            cur = &node.next;
        }
        items
    }

    pub fn save_to_file(&self, file_name: &str) -> bool {
        write_text_items(file_name, "L", self.collect_refs())
    }

    pub fn load_from_file(&mut self, file_name: &str) -> bool {
        let Some(items) = read_text_items(file_name, "L") else {
            return false;
        };
        self.create();
        for item in items {
            self.push_back(item);
        }
        true
    }

    pub fn save_binary(&self, file_name: &str) -> bool {
        write_binary_items(file_name, b'L', self.collect_refs())
    }

    pub fn load_binary(&mut self, file_name: &str) -> bool {
        let Some(items) = read_binary_items(file_name, b'L') else {
            return false;
        };
        self.create();
        for item in items {
            self.push_back(item);
        }
        true
    }
}

impl Default for ForwardList {
    fn default() -> Self {
        Self::new()
    }
}
