use crate::array::Array;
use std::borrow::Borrow;
use std::collections::hash_map::DefaultHasher;
use std::fmt::Display;
use std::hash::{Hash, Hasher};

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum CollisionMode {
    LinearProbing,
    DoubleHashing,
}

#[derive(Debug, Clone, PartialEq)]
enum SlotState {
    Empty,
    Occupied,
    Deleted,
}

#[derive(Debug, Clone)]
struct HashEntry<K, V> {
    key: Option<K>,
    value: Option<V>,
    state: SlotState,
}

impl<K, V> Default for HashEntry<K, V> {
    fn default() -> Self {
        Self {
            key: None,
            value: None,
            state: SlotState::Empty,
        }
    }
}

#[derive(Debug, Clone)]
pub struct HashTable<K: Hash + Eq + Clone, V: Clone> {
    slots: Array<HashEntry<K, V>>,
    capacity: usize,
    size: usize,
    deleted_count: usize,
    mode: CollisionMode,
    auto_rehash: bool,
    total_insert_probes: usize,
    total_find_probes: usize,
}

impl<K: Hash + Eq + Clone, V: Clone> Default for HashTable<K, V> {
    fn default() -> Self {
        Self::new(17, CollisionMode::DoubleHashing)
    }
}

impl<K: Hash + Eq + Clone, V: Clone> HashTable<K, V> {
    pub fn new(initial_capacity: usize, mode: CollisionMode) -> Self {
        Self::with_options(initial_capacity, mode, true)
    }

    pub fn with_options(initial_capacity: usize, mode: CollisionMode, auto_rehash: bool) -> Self {
        let cap = Self::next_prime(initial_capacity.max(3));
        let mut slots = Array::with_capacity(cap);
        for _ in 0..cap {
            slots.push_back(HashEntry::default());
        }
        Self {
            slots,
            capacity: cap,
            size: 0,
            deleted_count: 0,
            mode,
            auto_rehash,
            total_insert_probes: 0,
            total_find_probes: 0,
        }
    }

    fn is_prime(n: usize) -> bool {
        if n < 2 {
            return false;
        }
        if n == 2 || n == 3 {
            return true;
        }
        if n.is_multiple_of(2) || n.is_multiple_of(3) {
            return false;
        }
        let mut i = 5;
        while i * i <= n {
            if n.is_multiple_of(i) || n.is_multiple_of(i + 2) {
                return false;
            }
            i += 6;
        }
        true
    }

    fn next_prime(n: usize) -> usize {
        let mut candidate = n.max(3);
        if candidate.is_multiple_of(2) {
            candidate += 1;
        }
        while !Self::is_prime(candidate) {
            candidate += 2;
        }
        candidate
    }

    fn hash1<Q: Hash + ?Sized>(&self, key: &Q) -> usize {
        let mut hasher = DefaultHasher::new();
        key.hash(&mut hasher);
        (hasher.finish() as usize) % self.capacity
    }

    fn probe_step<Q: Hash + ?Sized>(&self, key: &Q) -> usize {
        if self.mode == CollisionMode::LinearProbing || self.capacity <= 2 {
            return 1;
        }
        let mut hasher = DefaultHasher::new();
        key.hash(&mut hasher);
        hasher.write_u8(0xAA);
        ((hasher.finish() as usize) % (self.capacity - 1)) + 1
    }

    pub fn insert(&mut self, key: K, value: V) -> bool {
        if self.auto_rehash && (self.size + self.deleted_count + 1) * 100 >= self.capacity * 75 {
            let target_cap = if self.size * 100 >= self.capacity * 60 {
                Self::next_prime(self.capacity * 2)
            } else {
                self.capacity
            };
            self.rehash(target_cap);
        }

        if self.size >= self.capacity {
            return false;
        }

        let h1 = self.hash1(&key);
        let step = self.probe_step(&key);
        let mut first_deleted: Option<usize> = None;
        let mut probes = 0;

        for i in 0..self.capacity {
            probes += 1;
            let idx = (h1 + i * step) % self.capacity;
            let entry = self.slots.get_mut(idx).expect("valid slot index");
            match entry.state {
                SlotState::Occupied => {
                    if entry.key.as_ref() == Some(&key) {
                        entry.value = Some(value);
                        self.total_insert_probes += probes;
                        return true;
                    }
                }
                SlotState::Deleted => {
                    if first_deleted.is_none() {
                        first_deleted = Some(idx);
                    }
                }
                SlotState::Empty => {
                    let target = first_deleted.unwrap_or(idx);
                    let dst = self.slots.get_mut(target).expect("valid slot index");
                    if dst.state == SlotState::Deleted && self.deleted_count > 0 {
                        self.deleted_count -= 1;
                    }
                    dst.key = Some(key);
                    dst.value = Some(value);
                    dst.state = SlotState::Occupied;
                    self.size += 1;
                    self.total_insert_probes += probes;
                    return true;
                }
            }
        }

        if let Some(target) = first_deleted {
            let dst = self.slots.get_mut(target).expect("valid slot index");
            if self.deleted_count > 0 {
                self.deleted_count -= 1;
            }
            dst.key = Some(key);
            dst.value = Some(value);
            dst.state = SlotState::Occupied;
            self.size += 1;
            self.total_insert_probes += probes;
            return true;
        }

        self.total_insert_probes += probes;
        false
    }

    pub fn find<Q: Hash + Eq + ?Sized>(&self, key: &Q) -> Option<V>
    where
        K: Borrow<Q>,
    {
        self.get(key).cloned()
    }

    pub fn get<Q: Hash + Eq + ?Sized>(&self, key: &Q) -> Option<&V>
    where
        K: Borrow<Q>,
    {
        if self.capacity == 0 {
            return None;
        }
        let h1 = self.hash1(key);
        let step = self.probe_step(key);

        for i in 0..self.capacity {
            let idx = (h1 + i * step) % self.capacity;
            let entry = self.slots.get(idx)?;
            match entry.state {
                SlotState::Empty => return None,
                SlotState::Occupied => {
                    if entry.key.as_ref().is_some_and(|k| k.borrow() == key) {
                        return entry.value.as_ref();
                    }
                }
                SlotState::Deleted => {}
            }
        }
        None
    }

    pub fn find_counted<Q: Hash + Eq + ?Sized>(&mut self, key: &Q) -> Option<V>
    where
        K: Borrow<Q>,
    {
        if self.capacity == 0 {
            return None;
        }
        let h1 = self.hash1(key);
        let step = self.probe_step(key);
        let mut probes = 0;

        for i in 0..self.capacity {
            probes += 1;
            let idx = (h1 + i * step) % self.capacity;
            let entry = self.slots.get(idx)?;
            match entry.state {
                SlotState::Empty => {
                    self.total_find_probes += probes;
                    return None;
                }
                SlotState::Occupied => {
                    if entry.key.as_ref().is_some_and(|k| k.borrow() == key) {
                        let res = entry.value.clone();
                        self.total_find_probes += probes;
                        return res;
                    }
                }
                SlotState::Deleted => {}
            }
        }
        self.total_find_probes += probes;
        None
    }

    pub fn contains<Q: Hash + Eq + ?Sized>(&self, key: &Q) -> bool
    where
        K: Borrow<Q>,
    {
        self.get(key).is_some()
    }

    pub fn remove<Q: Hash + Eq + ?Sized>(&mut self, key: &Q) -> bool
    where
        K: Borrow<Q>,
    {
        if self.capacity == 0 || self.size == 0 {
            return false;
        }
        let h1 = self.hash1(key);
        let step = self.probe_step(key);
        for i in 0..self.capacity {
            let idx = (h1 + i * step) % self.capacity;
            let entry = self.slots.get_mut(idx).expect("valid slot index");
            match entry.state {
                SlotState::Empty => return false,
                SlotState::Occupied => {
                    if entry.key.as_ref().is_some_and(|k| k.borrow() == key) {
                        entry.key = None;
                        entry.value = None;
                        entry.state = SlotState::Deleted;
                        self.size -= 1;
                        self.deleted_count += 1;
                        return true;
                    }
                }
                SlotState::Deleted => {}
            }
        }
        false
    }

    pub fn rehash(&mut self, new_capacity: usize) {
        let cap = Self::next_prime(new_capacity.max(self.size + 1));
        let old_entries = self.entries();
        let mut new_slots = Array::with_capacity(cap);
        for _ in 0..cap {
            new_slots.push_back(HashEntry::default());
        }
        self.slots = new_slots;
        self.capacity = cap;
        self.size = 0;
        self.deleted_count = 0;
        for (k, v) in old_entries {
            self.insert(k, v);
        }
    }

    pub fn clear(&mut self) {
        for i in 0..self.capacity {
            if let Some(entry) = self.slots.get_mut(i) {
                *entry = HashEntry::default();
            }
        }
        self.size = 0;
        self.deleted_count = 0;
        self.total_insert_probes = 0;
        self.total_find_probes = 0;
    }

    pub fn size(&self) -> usize {
        self.size
    }

    pub fn capacity(&self) -> usize {
        self.capacity
    }

    pub fn is_empty(&self) -> bool {
        self.size == 0
    }

    pub fn load_factor(&self) -> f64 {
        if self.capacity == 0 {
            0.0
        } else {
            self.size as f64 / self.capacity as f64
        }
    }

    pub fn collision_mode(&self) -> CollisionMode {
        self.mode
    }

    pub fn total_insert_probes(&self) -> usize {
        self.total_insert_probes
    }

    pub fn total_find_probes(&self) -> usize {
        self.total_find_probes
    }

    pub fn entries(&self) -> Vec<(K, V)> {
        let mut res = Vec::with_capacity(self.size);
        for entry in self.slots.as_slice() {
            if entry.state == SlotState::Occupied {
                if let (Some(k), Some(v)) = (&entry.key, &entry.value) {
                    res.push((k.clone(), v.clone()));
                }
            }
        }
        res
    }
}

impl<K: Hash + Eq + Clone + Display, V: Clone + Display> HashTable<K, V> {
    pub fn print(&self) {
        if self.size == 0 {
            println!("{{}}");
            return;
        }
        println!("{{");
        for (i, entry) in self.slots.as_slice().iter().enumerate() {
            if entry.state == SlotState::Occupied {
                if let (Some(k), Some(v)) = (&entry.key, &entry.value) {
                    println!("  [{i}] {k} => {v}");
                }
            }
        }
        println!("}}");
    }
}
