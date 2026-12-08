use crate::hash_util::{hash_primary, hash_secondary, next_prime, Bucket, SlotState};
use crate::io_util::{read_binary_pairs, read_text_pairs, write_binary_pairs, write_text_pairs};

#[derive(Debug, Clone)]
pub struct DoubleHashTable {
    buckets: Vec<Bucket>,
    size: usize,
    deleted_count: usize,
}

impl DoubleHashTable {
    pub fn new() -> Self {
        Self {
            buckets: vec![Bucket::empty(); 11],
            size: 0,
            deleted_count: 0,
        }
    }

    pub fn create(&mut self) {
        self.buckets = vec![Bucket::empty(); 11];
        self.size = 0;
        self.deleted_count = 0;
    }

    pub fn insert(&mut self, key: String, value: String) {
        if (self.size + self.deleted_count + 1) * 10 >= self.buckets.len() * 7 {
            self.rehash(self.buckets.len() * 2);
        }
        let cap = self.buckets.len();
        let h1 = hash_primary(&key, cap);
        let h2 = hash_secondary(&key, cap);
        let mut first_deleted = None;

        for step in 0..cap {
            let idx = (h1 + step * h2) % cap;
            match self.buckets[idx].state {
                SlotState::Empty => {
                    let target = first_deleted.unwrap_or(idx);
                    if first_deleted.is_some() {
                        self.deleted_count -= 1;
                    }
                    self.buckets[target] = Bucket {
                        key,
                        value,
                        state: SlotState::Occupied,
                    };
                    self.size += 1;
                    return;
                }
                SlotState::Deleted => {
                    if first_deleted.is_none() {
                        first_deleted = Some(idx);
                    }
                }
                SlotState::Occupied => {
                    if self.buckets[idx].key == key {
                        self.buckets[idx].value = value;
                        return;
                    }
                }
            }
        }

        if let Some(target) = first_deleted {
            self.deleted_count -= 1;
            self.buckets[target] = Bucket {
                key,
                value,
                state: SlotState::Occupied,
            };
            self.size += 1;
        }
    }

    pub fn get(&self, key: &str) -> String {
        self.find_slot(key).map_or_else(
            || String::from("NOT_FOUND"),
            |idx| self.buckets[idx].value.clone(),
        )
    }

    pub fn contains(&self, key: &str) -> bool {
        self.find_slot(key).is_some()
    }

    pub fn remove(&mut self, key: &str) -> bool {
        let Some(idx) = self.find_slot(key) else {
            return false;
        };
        self.buckets[idx].key.clear();
        self.buckets[idx].value.clear();
        self.buckets[idx].state = SlotState::Deleted;
        self.size -= 1;
        self.deleted_count += 1;
        true
    }

    pub fn get_size(&self) -> usize {
        self.size
    }

    pub fn print(&self) {
        if self.size == 0 {
            println!("[EMPTY DOUBLE HASH TABLE]");
            return;
        }
        for (i, b) in self.buckets.iter().enumerate() {
            if b.state == SlotState::Occupied {
                println!("[{i}] {} => {}", b.key, b.value);
            }
        }
    }

    pub fn swap(&mut self, other: &mut Self) {
        std::mem::swap(&mut self.buckets, &mut other.buckets);
        std::mem::swap(&mut self.size, &mut other.size);
        std::mem::swap(&mut self.deleted_count, &mut other.deleted_count);
    }

    pub fn save_to_file(&self, file_name: &str) -> bool {
        write_text_pairs(
            file_name,
            "H",
            self.buckets
                .iter()
                .filter(|b| b.state == SlotState::Occupied)
                .map(|b| (b.key.as_str(), b.value.as_str())),
        )
    }

    pub fn load_from_file(&mut self, file_name: &str) -> bool {
        let Some(pairs) = read_text_pairs(file_name, "H") else {
            return false;
        };
        let mut loaded = Self::new();
        for (k, v) in pairs {
            loaded.insert(k, v);
        }
        self.swap(&mut loaded);
        true
    }

    pub fn save_binary(&self, file_name: &str) -> bool {
        write_binary_pairs(
            file_name,
            b'H',
            self.buckets
                .iter()
                .filter(|b| b.state == SlotState::Occupied)
                .map(|b| (b.key.as_str(), b.value.as_str())),
        )
    }

    pub fn load_binary(&mut self, file_name: &str) -> bool {
        let Some(pairs) = read_binary_pairs(file_name, b'H') else {
            return false;
        };
        let mut loaded = Self::new();
        for (k, v) in pairs {
            loaded.insert(k, v);
        }
        self.swap(&mut loaded);
        true
    }

    fn find_slot(&self, key: &str) -> Option<usize> {
        let cap = self.buckets.len();
        let h1 = hash_primary(key, cap);
        let h2 = hash_secondary(key, cap);
        for step in 0..cap {
            let idx = (h1 + step * h2) % cap;
            match self.buckets[idx].state {
                SlotState::Empty => return None,
                SlotState::Occupied if self.buckets[idx].key == key => return Some(idx),
                _ => {}
            }
        }
        None
    }

    fn rehash(&mut self, min_cap: usize) {
        let new_cap = next_prime(min_cap);
        let old = std::mem::replace(&mut self.buckets, vec![Bucket::empty(); new_cap]);
        self.size = 0;
        self.deleted_count = 0;
        for b in old {
            if b.state == SlotState::Occupied {
                self.insert(b.key, b.value);
            }
        }
    }
}

impl Default for DoubleHashTable {
    fn default() -> Self {
        Self::new()
    }
}
