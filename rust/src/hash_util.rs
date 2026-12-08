#[derive(Debug, Clone, Copy, PartialEq, Eq)]
pub enum SlotState {
    Empty,
    Occupied,
    Deleted,
}

#[derive(Debug, Clone)]
pub struct Bucket {
    pub key: String,
    pub value: String,
    pub state: SlotState,
}

impl Bucket {
    pub fn empty() -> Self {
        Self {
            key: String::new(),
            value: String::new(),
            state: SlotState::Empty,
        }
    }
}

pub fn is_prime(n: usize) -> bool {
    if n < 2 {
        return false;
    }
    let mut i = 2;
    while i * i <= n {
        if n.is_multiple_of(i) {
            return false;
        }
        i += 1;
    }
    true
}

pub fn next_prime(n: usize) -> usize {
    let mut candidate = if n <= 2 {
        2
    } else if n.is_multiple_of(2) {
        n + 1
    } else {
        n
    };
    while !is_prime(candidate) {
        candidate += 2;
    }
    candidate
}

pub fn hash_primary(key: &str, modulus: usize) -> usize {
    let mut h: u32 = 2_166_136_261;
    for b in key.as_bytes() {
        h ^= u32::from(*b);
        h = h.wrapping_mul(16_777_619);
    }
    (h as usize) % modulus
}

pub fn hash_secondary(key: &str, modulus: usize) -> usize {
    let mut h: u32 = 5_381;
    for b in key.as_bytes() {
        h = h.wrapping_mul(33).wrapping_add(u32::from(*b));
    }
    1 + ((h as usize) % (modulus - 1))
}
